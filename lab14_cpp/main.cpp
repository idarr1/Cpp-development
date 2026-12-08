#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

// Часть 1. Задача о рюкзаке (Вариант 7: рекурсия + мемоизация)

int knapsackMemo(int i, int w, const vector<int>& weights,
    const vector<int>& values, vector<vector<int>>& memo) {
    // Базовый случай: предметов нет или вместимость равна 0
    if (i == 0 || w == 0) return 0;

    // Если результат уже вычислен — берём из таблицы мемоизации
    if (memo[i][w] != -1) return memo[i][w];

    // Если текущий предмет не помещается, пропускаем его
    if (weights[i - 1] > w) {
        memo[i][w] = knapsackMemo(i - 1, w, weights, values, memo);
    }
    else {
        int skipItem = knapsackMemo(i - 1, w, weights, values, memo);
        int takeItem = knapsackMemo(i - 1, w - weights[i - 1], weights, values, memo) + values[i - 1];
        memo[i][w] = max(skipItem, takeItem);
    }

    return memo[i][w];
}

// Восстановление выбранных предметов по таблице мемоизации
vector<int> recoverKnapsackItems(int n, int W, const vector<int>& weights,
    const vector<int>& values, vector<vector<int>>& memo) {
    vector<int> selected;
    int w = W;
    for (int i = n; i > 0; i--) {
        int curr = knapsackMemo(i, w, weights, values, memo);
        int prev = knapsackMemo(i - 1, w, weights, values, memo);
        if (curr != prev) {
            selected.push_back(i - 1);
            w -= weights[i - 1];
        }
    }
    reverse(selected.begin(), selected.end());
    return selected;
}

// Вывод таблицы мемоизации для наглядности
void printMemoTable(const vector<vector<int>>& memo) {
    cout << "\nТаблица мемоизации (значения -1 не запрашивались):\n";
    cout << setw(4) << "i\\w";
    for (size_t w = 0; w < memo[0].size(); w++) {
        cout << setw(4) << w;
    }
    cout << "\n";

    for (size_t i = 0; i < memo.size(); i++) {
        cout << setw(4) << i;
        for (size_t w = 0; w < memo[i].size(); w++) {
            if (memo[i][w] == -1) cout << setw(4) << ".";
            else cout << setw(4) << memo[i][w];
        }
        cout << "\n";
    }
}

// Часть 2. LCS для строк с кириллицей (Вариант 7: табличный метод)

// Разбиение строки на символы (корректно обрабатывает 2-байтовую кириллицу UTF-8 и 1-байтовую CP1251)
vector<string> splitToSymbols(const string& s) {
    vector<string> symbols;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        // Проверка на 2-байтовый символ UTF-8 (кириллица: 0xD0..0xD1 + 0x80..0xBF)
        if ((c & 0xE0) == 0xC0 && i + 1 < s.size() &&
            (static_cast<unsigned char>(s[i + 1]) & 0xC0) == 0x80) {
            symbols.push_back(s.substr(i, 2));
            i += 2;
        }
        else {
            symbols.push_back(s.substr(i, 1));
            i += 1;
        }
    }
    return symbols;
}

struct LCSResult {
    int length;
    string subsequence;
    vector<vector<int>> dp;
};

LCSResult solveLCS(const string& X, const string& Y) {
    vector<string> sx = splitToSymbols(X);
    vector<string> sy = splitToSymbols(Y);

    int m = static_cast<int>(sx.size());
    int n = static_cast<int>(sy.size());

    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Заполнение таблицы ДП снизу вверх (bottom-up)
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (sx[i - 1] == sy[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            }
            else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Восстановление самой подпоследовательности
    string lcsStr;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (sx[i - 1] == sy[j - 1]) {
            lcsStr = sx[i - 1] + lcsStr;
            i--;
            j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1]) {
            i--;
        }
        else {
            j--;
        }
    }

    return { dp[m][n], lcsStr, dp };
}

void printLCSTable(const vector<vector<int>>& dp, const string& X, const string& Y) {
    vector<string> sx = splitToSymbols(X);
    vector<string> sy = splitToSymbols(Y);

    cout << "\nТаблица ДП для LCS:\n";
    cout << "      ";
    for (const auto& ch : sy) cout << setw(3) << ch;
    cout << "\n";

    for (size_t i = 0; i < dp.size(); i++) {
        if (i == 0) cout << "   ";
        else cout << setw(3) << sx[i - 1];

        for (size_t j = 0; j < dp[i].size(); j++) {
            cout << setw(3) << dp[i][j];
        }
        cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ЛР №14. Динамическое программирование (Вариант 7)\n";
    cout << "Выберите режим ввода (1 - пример из методички, 2 - ввод вручную): ";
    int mode = 1;
    if (!(cin >> mode)) mode = 1;

    // 1. Задача о рюкзаке (рекурсия + мемоизация)
    int n, W;
    vector<int> weights, values;

    if (mode == 2) {
        cout << "\n1. Задача о рюкзаке (0/1)\n";
        cout << "Введите количество предметов и вместимость рюкзака: ";
        cin >> n >> W;
        weights.resize(n);
        values.resize(n);
        for (int i = 0; i < n; i++) {
            cout << "Предмет " << i << " (вес и ценность): ";
            cin >> weights[i] >> values[i];
        }
    }
    else {
        n = 4;
        W = 10;
        weights = { 2, 3, 4, 5 };
        values = { 3, 4, 5, 8 };
        cout << "\n1. Задача о рюкзаке (рекурсия + мемоизация)\n";
        cout << "Вместимость рюкзака: " << W << "\n";
        for (int i = 0; i < n; i++) {
            cout << "Предмет " << i << ": вес = " << weights[i]
                << ", ценность = " << values[i] << "\n";
        }
    }

    vector<vector<int>> memo(n + 1, vector<int>(W + 1, -1));
    int maxValue = knapsackMemo(n, W, weights, values, memo);
    vector<int> selected = recoverKnapsackItems(n, W, weights, values, memo);

    cout << "Максимальная стоимость: " << maxValue << "\n";
    cout << "Выбранные предметы (индексы): ";
    int totalWeight = 0;
    for (int idx : selected) {
        cout << idx << " ";
        totalWeight += weights[idx];
    }
    cout << "\nСуммарный вес выбранных предметов: " << totalWeight << " из " << W << "\n";
    printMemoTable(memo);

    // 2. Наибольшая общая подпоследовательность (кириллица, табличный метод)
    string X, Y;
    if (mode == 2) {
        cout << "\n2. Наибольшая общая подпоследовательность (LCS, кириллица)\n";
        cout << "Введите первую строку: ";
        cin >> X;
        cout << "Введите вторую строку: ";
        cin >> Y;
    }
    else {
        X = "АБВГДАБ";
        Y = "БДГАБА";
        cout << "\n2. Наибольшая общая подпоследовательность (LCS, кириллица)\n";
        cout << "Строка X: " << X << "\n";
        cout << "Строка Y: " << Y << "\n";
    }

    LCSResult res = solveLCS(X, Y);
    cout << "Длина LCS: " << res.length << "\n";
    cout << "LCS: " << res.subsequence << "\n";
    printLCSTable(res.dp, X, Y);

    return 0;
}