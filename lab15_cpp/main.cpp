#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

using namespace std;

// Часть 1. Префикс-функция и алгоритм КМП (Вариант 7: поиск без перекрытия)

vector<int> computePrefixFunction(const string& pattern) {
    int m = static_cast<int>(pattern.length());
    vector<int> pi(m, 0);

    for (int i = 1; i < m; i++) {
        int j = pi[i - 1];
        while (j > 0 && pattern[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (pattern[i] == pattern[j]) {
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

// КМП-поиск без перекрытия вхождений (Вариант 7)
vector<int> kmpSearchNoOverlap(const string& text, const string& pattern) {
    vector<int> positions;
    int n = static_cast<int>(text.length());
    int m = static_cast<int>(pattern.length());

    if (m == 0 || m > n) return positions;

    vector<int> pi = computePrefixFunction(pattern);
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j > 0 && text[i] != pattern[j]) {
            j = pi[j - 1];
        }
        if (text[i] == pattern[j]) {
            j++;
        }
        if (j == m) {
            positions.push_back(i - m + 1);
            j = 0; // Сбрасываем j в 0, чтобы следующее вхождение не перекрывало текущее
        }
    }
    return positions;
}

// Часть 2. STL (Вариант 7: поиск ближайшего числа в отсортированном массиве)

int findClosestNumber(const vector<int>& sortedArr, int target) {
    if (sortedArr.empty()) return 0;

    // lower_bound возвращает итератор на первый элемент >= target за O(log n)
    auto it = lower_bound(sortedArr.begin(), sortedArr.end(), target);

    // Если target больше всех элементов — ближайший последний
    if (it == sortedArr.end()) {
        return sortedArr.back();
    }
    // Если target меньше или равен первому элементу — ближайший первый
    if (it == sortedArr.begin()) {
        return sortedArr.front();
    }

    // Сравниваем найденный элемент (>= target) и предыдущий (< target)
    int rightVal = *it;
    int leftVal = *(it - 1);

    if (abs(target - leftVal) <= abs(rightVal - target)) {
        return leftVal;
    }
    return rightVal;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ЛР №15. Алгоритм КМП и обзор STL (Вариант 7)\n";
    cout << "Режим ввода (1 - готовый пример, 2 - ввод с клавиатуры): ";
    int mode = 1;
    if (!(cin >> mode)) mode = 1;

    // Часть 1 и 3: поиск подстроки КМП без перекрытия
    string text, pattern;
    if (mode == 2) {
        cout << "\n1. Алгоритм КМП (поиск без перекрытия)\n";
        cout << "Введите текст (без пробелов): ";
        cin >> text;
        cout << "Введите образец: ";
        cin >> pattern;
    }
    else {
        text = "ababababa";
        pattern = "aba";
        cout << "\n1. Алгоритм КМП (поиск без перекрытия)\n";
        cout << "Текст: " << text << "\n";
        cout << "Образец: " << pattern << "\n";
    }

    vector<int> pi = computePrefixFunction(pattern);
    cout << "Префикс-функция образца: ";
    for (int val : pi) cout << val << " ";
    cout << "\n";

    vector<int> positions = kmpSearchNoOverlap(text, pattern);
    cout << "Позиции вхождений (без перекрытия): ";
    if (positions.empty()) {
        cout << "не найдены\n";
    }
    else {
        for (int pos : positions) cout << pos << " ";
        cout << "\nКоличество вхождений: " << positions.size() << "\n";
    }

    // Часть 2: STL (vector + lower_bound)
    cout << "\n2. STL: поиск ближайшего числа в отсортированном массиве\n";
    vector<int> numbers = { 2, 5, 10, 14, 21, 30, 45, 60 };
    cout << "Отсортированный массив: ";
    for (int x : numbers) cout << x << " ";
    cout << "\n";

    if (mode == 2) {
        int target;
        cout << "Введите искомое число: ";
        cin >> target;
        cout << "Ближайшее к " << target << ": " << findClosestNumber(numbers, target) << "\n";
    }
    else {
        vector<int> queries = { 1, 12, 13, 25, 100 };
        for (int q : queries) {
            cout << "Ближайшее к " << q << ": " << findClosestNumber(numbers, q) << "\n";
        }
    }

    return 0;
}