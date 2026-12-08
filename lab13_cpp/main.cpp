#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>
#include <limits>

using namespace std;
using namespace std::chrono;

const double INF = 1e18;

// Структура ребра с вещественным весом (Вариант 7)
struct Edge {
    int u, v;
    double weight;
    Edge(int u, int v, double w) : u(u), v(v), weight(w) {}
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

// СИСТЕМА НЕПЕРЕСЕКАЮЩИХСЯ МНОЖЕСТВ (DSU) для алгоритма Краскала
class DSU {
private:
    vector<int> parent;
    vector<int> rank;

public:
    DSU(int n) : parent(n), rank(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    // Поиск корня множества со сжатием пути
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    // Объединение двух множеств по рангу
    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return;

        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }

    bool connected(int x, int y) {
        return find(x) == find(y);
    }
};

// КЛАСС ГРАФА ДЛЯ ПОСТРОЕНИЯ MST 
class GraphMST {
private:
    int V;
    vector<vector<double>> adj; // Матрица смежности для алгоритма Прима O(V^2)
    vector<Edge> edges;         // Список рёбер для алгоритма Краскала

    void dfsComp(int v, vector<bool>& visited, vector<int>& comp) const {
        visited[v] = true;
        comp.push_back(v);
        for (int u = 0; u < V; u++) {
            if (adj[v][u] > 0 && !visited[u]) {
                dfsComp(u, visited, comp);
            }
        }
    }

public:
    GraphMST(int vertices) : V(vertices) {
        adj.assign(V, vector<double>(V, 0.0));
    }

    void addEdge(int u, int v, double weight) {
        if (u < 0 || u >= V || v < 0 || v >= V || u == v) return;
        adj[u][v] = weight;
        adj[v][u] = weight;
        edges.push_back(Edge(u, v, weight));
    }

    // Вывод компонент связности (если граф несвязный)
    void printConnectedComponents(const vector<string>& names = {}) const {
        vector<bool> visited(V, false);
        int compNum = 0;
        cout << "Компоненты связности:\n";
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                vector<int> comp;
                dfsComp(i, visited, comp);
                cout << "  Компонента " << ++compNum << ": { ";
                for (int v : comp) {
                    if (!names.empty()) cout << names[v] << " ";
                    else cout << v << " ";
                }
                cout << "}\n";
            }
        }
    }

    // ЧАСТЬ 1. АЛГОРИТМ ПРИМА O(V^2) С УКАЗАННОЙ НАЧАЛЬНОЙ ВЕРШИНОЙ
    double primMST(int start, vector<Edge>& mstEdges, bool verbose = false) const {
        mstEdges.clear();
        if (V == 0 || start < 0 || start >= V) return -1.0;

        vector<double> minEdge(V, INF);
        vector<bool> inMST(V, false);
        vector<int> parent(V, -1);

        minEdge[start] = 0.0;
        double totalWeight = 0.0;

        for (int i = 0; i < V; i++) {
            // Линейный поиск вершины с минимальным весом ребра до текущего MST
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!inMST[j] && (u == -1 || minEdge[j] < minEdge[u])) {
                    u = j;
                }
            }

            // Если вершина недостижима — граф несвязный
            if (u == -1 || minEdge[u] == INF) {
                if (verbose) cout << "Граф не связный! Полное MST построить невозможно.\n";
                return -1.0;
            }

            inMST[u] = true;
            totalWeight += minEdge[u];

            if (parent[u] != -1) {
                mstEdges.push_back(Edge(parent[u], u, minEdge[u]));
            }

            // Обновляем минимальные рёбра для всех соседей вершины u
            for (int v = 0; v < V; v++) {
                if (adj[u][v] > 0 && !inMST[v] && adj[u][v] < minEdge[v]) {
                    minEdge[v] = adj[u][v];
                    parent[v] = u;
                }
            }
        }

        return totalWeight;
    }

    // ЧАСТЬ 2. АЛГОРИТМ КРАСКАЛА С ВЕЩЕСТВЕННЫМИ ВЕСАМИ И DSU 
    double kruskalMST(vector<Edge>& mstEdges, bool verbose = false) const {
        mstEdges.clear();
        if (V == 0) return -1.0;

        vector<Edge> sortedEdges = edges;
        sort(sortedEdges.begin(), sortedEdges.end()); // Простая сортировка по весу

        DSU dsu(V);
        double totalWeight = 0.0;

        for (const Edge& e : sortedEdges) {
            // Добавляем ребро, только если оно не образует цикл
            if (!dsu.connected(e.u, e.v)) {
                dsu.unite(e.u, e.v);
                totalWeight += e.weight;
                mstEdges.push_back(e);
                if ((int)mstEdges.size() == V - 1) break;
            }
        }

        if ((int)mstEdges.size() != V - 1) {
            if (verbose) cout << "Граф не связный! Полное MST построить невозможно.\n";
            return -1.0;
        }

        return totalWeight;
    }
};

// Генератор случайного связного графа с заданной плотностью рёбер (%)
GraphMST generateGraph(int V, int densityPercent, mt19937& rng) {
    GraphMST g(V);
    uniform_real_distribution<double> weightDist(1.0, 50.0);
    uniform_int_distribution<int> probDist(0, 99);

    // Гарантируем связность цепочкой
    for (int i = 0; i < V - 1; i++) {
        g.addEdge(i, i + 1, weightDist(rng));
    }

    // Добавляем остальные рёбра с заданной плотностью
    for (int i = 0; i < V; i++) {
        for (int j = i + 2; j < V; j++) {
            if (probDist(rng) < densityPercent) {
                g.addEdge(i, j, weightDist(rng));
            }
        }
    }
    return g;
}

int main() {
    setlocale(LC_ALL, "Russian");
    cout << fixed << setprecision(2);

    cout << "ЧАСТЬ 1 и 2. ПРИМ И КРАСКАЛ\n";
    GraphMST g(5);
    g.addEdge(0, 1, 2.5);
    g.addEdge(0, 3, 6.2);
    g.addEdge(1, 2, 3.1);
    g.addEdge(1, 3, 8.4);
    g.addEdge(1, 4, 5.0);
    g.addEdge(2, 4, 7.3);
    g.addEdge(3, 4, 9.1);

    int startVertex = 2; // Указанная начальная вершина
    vector<Edge> primEdges, kruskalEdges;

    double wPrim = g.primMST(startVertex, primEdges, true);
    cout << "Алгоритм Прима O(V^2) от вершины " << startVertex << ":\n";
    for (const auto& e : primEdges) {
        cout << "  " << e.u << " - " << e.v << " (вес: " << e.weight << ")\n";
    }
    cout << "Общий вес MST (Прим): " << wPrim << "\n\n";

    double wKruskal = g.kruskalMST(kruskalEdges, true);
    cout << "Алгоритм Краскала (DSU, вещественные веса):\n";
    for (const auto& e : kruskalEdges) {
        cout << "  " << e.u << " - " << e.v << " (вес: " << e.weight << ")\n";
    }
    cout << "Общий вес MST (Краскал): " << wKruskal << "\n\n";

    cout << "ЧАСТЬ 3. ЗАДАЧА О ПРОКЛАДКЕ СЕТЕЙ (ГОРОДА A-F)\n";
    vector<string> cities = { "A", "B", "C", "D", "E", "F" };
    GraphMST roadNet(6);
    roadNet.addEdge(0, 1, 4.0); // A-B
    roadNet.addEdge(0, 2, 3.0); // A-C
    roadNet.addEdge(1, 2, 2.0); // B-C
    roadNet.addEdge(1, 3, 2.0); // B-D
    roadNet.addEdge(2, 4, 3.0); // C-E
    roadNet.addEdge(3, 4, 5.0); // D-E
    roadNet.addEdge(4, 5, 5.0); // E-F

    vector<Edge> roads;
    double minCost = roadNet.kruskalMST(roads, true);
    cout << "Минимальная стоимость строительства дорог: " << minCost << "\n";
    cout << "Дороги для строительства:\n";
    for (const auto& e : roads) {
        cout << "  " << cities[e.u] << " - " << cities[e.v]
            << " (стоимость: " << e.weight << ")\n";
    }

    // Демонстрация обработки несвязного графа
    cout << "\nПроверка на несвязном графе (5 городов, 2 изолированные сети):\n";
    GraphMST disconnected(5);
    disconnected.addEdge(0, 1, 1.5);
    disconnected.addEdge(1, 2, 2.5);
    disconnected.addEdge(3, 4, 4.0);
    vector<Edge> discEdges;
    if (disconnected.kruskalMST(discEdges, true) < 0) {
        disconnected.printConnectedComponents({ "A", "B", "C", "D", "E" });
    }

    cout << "\nСРАВНЕНИЕ ПРОИЗВОДИТЕЛЬНОСТИ (V = 100)\n";
    mt19937 rng(42);
    cout << left << setw(16) << "Плотность (%)"
        << setw(18) << "Прим (мкс)"
        << setw(18) << "Краскал (мкс)" << "\n";
    cout << string(52, '-') << "\n";

    for (int density : { 15, 50, 90 }) {
        GraphMST benchG = generateGraph(100, density, rng);
        vector<Edge> tmp;

        auto t1 = high_resolution_clock::now();
        benchG.primMST(0, tmp);
        auto t2 = high_resolution_clock::now();
        long long primUs = duration_cast<microseconds>(t2 - t1).count();

        auto t3 = high_resolution_clock::now();
        benchG.kruskalMST(tmp);
        auto t4 = high_resolution_clock::now();
        long long kruskalUs = duration_cast<microseconds>(t4 - t3).count();

        cout << left << setw(16) << density
            << setw(18) << primUs
            << setw(18) << kruskalUs << "\n";
    }

    return 0;
}