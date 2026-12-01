#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

const int INF = 1e9;

// КЛАСС ГРАФА (Вариант 7: Дейкстра O(V^2) на разреженном графе,
//              Флойд-Уоршелл на неориентированном графе + диаметр графа)

class Graph {
private:
    int V;                      // Количество вершин
    vector<vector<int>> adj;    // Матрица смежности

public:
    Graph(int vertices) : V(vertices) {
        adj.assign(V, vector<int>(V, 0));
    }

    // Добавление неориентированного взвешенного ребра
    void addEdge(int u, int v, int weight) {
        if (u < 0 || u >= V || v < 0 || v >= V || u == v) return;
        adj[u][v] = weight;
        adj[v][u] = weight;
    }

    // Вывод матрицы смежности
    void printMatrix() const {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                cout << setw(4) << adj[i][j];
            }
            cout << "\n";
        }
    }

    // ЧАСТЬ 1. АЛГОРИТМ ДЕЙКСТРЫ БЕЗ ОПТИМИЗАЦИИ O(V^2)
    // Возвращает пару: {вектор кратчайших расстояний, вектор предков для пути}
    pair<vector<int>, vector<int>> dijkstra(int start) const {
        vector<int> dist(V, INF);       
        vector<int> prev(V, -1);        
        vector<bool> visited(V, false); 

        dist[start] = 0;

        for (int i = 0; i < V - 1; i++) {
            // 1. Линейный поиск непосещённой вершины с минимальным расстоянием 
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!visited[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }

            if (u == -1 || dist[u] == INF) break;

            visited[u] = true;

            // 2. Релаксация всех исходящих рёбер из вершины u
            for (int v = 0; v < V; v++) {
                if (adj[u][v] > 0 && !visited[v]) {
                    if (dist[u] + adj[u][v] < dist[v]) {
                        dist[v] = dist[u] + adj[u][v];
                        prev[v] = u;
                    }
                }
            }
        }

        return { dist, prev };
    }

    // Восстановление кратчайшего пути после алгоритма Дейкстры
    vector<int> getDijkstraPath(int start, int end, const vector<int>& prev) const {
        vector<int> path;
        if (start < 0 || start >= V || end < 0 || end >= V) return path;
        if (prev[end] == -1 && start != end) return path; 

        for (int v = end; v != -1; v = prev[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
        return path;
    }

    // ЧАСТЬ 2. АЛГОРИТМ ФЛОЙДА-УОРШЕЛЛА 
    pair<vector<vector<int>>, vector<vector<int>>> floydWarshall() const {
        vector<vector<int>> dist(V, vector<int>(V, INF));
        vector<vector<int>> next(V, vector<int>(V, -1));

        // Инициализация начальных расстояний из матрицы смежности
        for (int i = 0; i < V; i++) {
            dist[i][i] = 0;
            for (int j = 0; j < V; j++) {
                if (adj[i][j] != 0) {
                    dist[i][j] = adj[i][j];
                    next[i][j] = j;
                }
            }
        }

        // Тройной цикл динамического программирования: k — промежуточная вершина
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] < INF && dist[k][j] < INF) {
                        if (dist[i][k] + dist[k][j] < dist[i][j]) {
                            dist[i][j] = dist[i][k] + dist[k][j];
                            next[i][j] = next[i][k];
                        }
                    }
                }
            }
        }

        return { dist, next };
    }

    // Восстановление пути между u и v после алгоритма Флойда-Уоршелла
    vector<int> getFloydPath(int u, int v, const vector<vector<int>>& next) const {
        if (u < 0 || u >= V || v < 0 || v >= V || next[u][v] == -1) return {};
        vector<int> path = { u };
        while (u != v) {
            u = next[u][v];
            path.push_back(u);
        }
        return path;
    }

    // Проверка наличия отрицательных циклов
    bool hasNegativeCycle(const vector<vector<int>>& dist) const {
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) return true;
        }
        return false;
    }

    // Дополнительное задание (Вариант 7): поиск диаметра графа
    // Диаметр = максимальное кратчайшее расстояние среди всех достижимых пар вершин
    int getDiameter(const vector<vector<int>>& dist, int& fromU, int& toV) const {
        int diameter = 0;
        fromU = 0;
        toV = 0;
        for (int i = 0; i < V; i++) {
            for (int j = i + 1; j < V; j++) {
                if (dist[i][j] < INF && dist[i][j] > diameter) {
                    diameter = dist[i][j];
                    fromU = i;
                    toV = j;
                }
            }
        }
        return diameter;
    }
};

Graph generateSparseGraph(int V, mt19937& rng) {
    Graph g(V);
    uniform_int_distribution<int> weightDist(1, 20);
    uniform_int_distribution<int> vertexDist(0, V - 1);

    for (int i = 0; i < V - 1; i++) {
        g.addEdge(i, i + 1, weightDist(rng));
    }

    for (int i = 0; i < V; i++) {
        int u = vertexDist(rng);
        int v = vertexDist(rng);
        if (u != v) {
            g.addEdge(u, v, weightDist(rng));
        }
    }
    return g;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ЧАСТЬ 1 и 2. ДЕЙКСТРА И ФЛОЙД-УОРШЕЛЛ (Вариант 7)\n";
    Graph g(6);
    g.addEdge(0, 1, 4);
    g.addEdge(0, 2, 2);
    g.addEdge(1, 2, 1);
    g.addEdge(1, 3, 5);
    g.addEdge(2, 4, 8);
    g.addEdge(3, 4, 2);
    g.addEdge(3, 5, 6);
    g.addEdge(4, 5, 3);

    cout << "Матрица смежности разреженного графа (V=6, E=8):\n";
    g.printMatrix();

    // 1. Алгоритм Дейкстры от вершины 0
    auto [distD, prevD] = g.dijkstra(0);
    cout << "\nАлгоритм Дейкстры O(V^2) от вершины 0:\n";
    for (int i = 0; i < 6; i++) {
        cout << "  До " << i << ": ";
        if (distD[i] == INF) {
            cout << "недостижима\n";
        }
        else {
            cout << distD[i] << " (путь: ";
            vector<int> path = g.getDijkstraPath(0, i, prevD);
            for (size_t k = 0; k < path.size(); k++) {
                cout << path[k] << (k + 1 < path.size() ? " -> " : "");
            }
            cout << ")\n";
        }
    }

    // 2. Алгоритм Флойда-Уоршелла и диаметр графа
    auto [distFW, nextFW] = g.floydWarshall();
    cout << "\nМатрица кратчайших расстояний (Флойд-Уоршелл):\n";
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            if (distFW[i][j] == INF) cout << setw(4) << "INF";
            else cout << setw(4) << distFW[i][j];
        }
        cout << "\n";
    }

    cout << "Проверка на отрицательные циклы: "
        << (g.hasNegativeCycle(distFW) ? "найден" : "отсутствуют") << "\n";

    int dFrom = 0, dTo = 0;
    int diameter = g.getDiameter(distFW, dFrom, dTo);
    cout << "Диаметр графа (Вариант 7): " << diameter
        << " (между вершинами " << dFrom << " и " << dTo << ", путь: ";
    vector<int> diamPath = g.getFloydPath(dFrom, dTo, nextFW);
    for (size_t k = 0; k < diamPath.size(); k++) {
        cout << diamPath[k] << (k + 1 < diamPath.size() ? " -> " : "");
    }
    cout << ")\n";

    cout << "\nЧАСТЬ 3. СРАВНИТЕЛЬНЫЙ АНАЛИЗ\n";
    mt19937 rng(42);

    // 1. Граф на 20 вершин со случайными весами и проверка совпадения результатов
    Graph g20 = generateSparseGraph(20, rng);
    int startNode = 3;
    auto [d20, p20] = g20.dijkstra(startNode);
    auto [fw20, n20] = g20.floydWarshall();

    bool allMatch = true;
    for (int v = 0; v < 20; v++) {
        if (d20[v] != fw20[startNode][v]) allMatch = false;
    }
    cout << "Тест на V=20 (старт = " << startNode << "): расстояния Дейкстры и Флойда-Уоршелла "
        << (allMatch ? "ПОЛНОСТЬЮ СОВПАДАЮТ" : "РАЗЛИЧАЮТСЯ") << "\n";
    cout << "  Пример (3 -> 15): Дейкстра = " << d20[15]
        << ", Флойд-Уоршелл = " << fw20[startNode][15] << "\n\n";

    // 2. Замер времени выполнения для V = 10, 20, 50, 100
    cout << "Замер времени выполнения (мс):\n";
    cout << left << setw(8) << "V"
        << setw(22) << "Дейкстра (1 старт)"
        << setw(25) << "Флойд-Уоршелл (все пары)" << "\n";
    cout << string(55, '-') << "\n";

    for (int vCount : { 10, 20, 50, 100 }) {
        Graph testG = generateSparseGraph(vCount, rng);

        // Повторяем 100 раз для точности измерения на малых V и усредняем
        const int RUNS = 100;

        auto t1 = high_resolution_clock::now();
        for (int r = 0; r < RUNS; r++) {
            auto resD = testG.dijkstra(0);
        }
        auto t2 = high_resolution_clock::now();
        double timeDijkstra = duration<double, milli>(t2 - t1).count() / RUNS;

        auto t3 = high_resolution_clock::now();
        for (int r = 0; r < RUNS; r++) {
            auto resFW = testG.floydWarshall();
        }
        auto t4 = high_resolution_clock::now();
        double timeFW = duration<double, milli>(t4 - t3).count() / RUNS;

        cout << left << fixed << setprecision(4)
            << setw(8) << vCount
            << setw(22) << timeDijkstra
            << setw(25) << timeFW << "\n";
    }

    return 0;
}