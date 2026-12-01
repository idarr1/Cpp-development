#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
#include <utility>

using namespace std;

// ОРИЕНТИРОВАННЫЙ ВЗВЕШЕННЫЙ ГРАФ
// Способ хранения: список смежности

class Graph {
private:
    int V; // Вершины
    vector<vector<pair<int, int>>> adj; //куда ведёт ребро, вес

    // Вспомогательная рекурсивная функция для обхода в глубину (DFS)
    void dfsRecursiveUtil(int v, vector<bool>& visited) const {
        visited[v] = true;
        cout << v << " ";  

        // Перебираем всех соседей, в которых можно попасть из v
        for (const auto& edge : adj[v]) {
            int to = edge.first; 
            if (!visited[to]) {
                dfsRecursiveUtil(to, visited);
            }
        }
    }

    // Вспомогательный DFS для поиска компонент связности.
    void componentDfs(int v, const vector<vector<int>>& undirectedAdj,
        vector<bool>& visited, vector<int>& comp) const {
        visited[v] = true;   
        comp.push_back(v);   

        for (int to : undirectedAdj[v]) {
            if (!visited[to]) {
                componentDfs(to, undirectedAdj, visited, comp);
            }
        }
    }

public:
    // Конструктор: создаёт граф с заданным числом вершин
    Graph(int vertices = 0) : V(vertices) {
        if (V > 0) adj.resize(V); 
    }

    bool isEmpty() const {
        return V == 0;
    }

    void addEdge(int u, int v, int weight = 1) {
        if (u < 0 || u >= V || v < 0 || v >= V) {
            cout << "Ошибка: некорректные вершины (" << u << ", " << v << ")\n";
            return;
        }

        for (auto& edge : adj[u]) {
            if (edge.first == v) {
                edge.second = weight;
                return;
            }
        }

        adj[u].push_back({ v, weight });
    }

    void removeEdge(int u, int v) {
        if (u < 0 || u >= V || v < 0 || v >= V) return;

        auto& list = adj[u]; 
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == v) {
                list.erase(it);
                return;
            }
        }
    }

    void print() const {
        if (isEmpty()) {
            cout << "Граф пуст.\n";
            return;
        }

        for (int i = 0; i < V; i++) {
            cout << i << " -> ";
            if (adj[i].empty()) {
                cout << "нет исходящих рёбер";
            }
            else {
                for (size_t j = 0; j < adj[i].size(); j++) {
                    cout << adj[i][j].first << " (вес=" << adj[i][j].second << ")";
                    if (j + 1 < adj[i].size()) cout << ", ";
                }
            }
            cout << "\n";
        }
    }

    // 1. Рекурсивный обход в глубину (DFS)
    void DFS_recursive(int start) const {
        if (isEmpty() || start < 0 || start >= V) {
            cout << "DFS невозможен: граф пуст или неверная вершина.\n";
            return;
        }
        vector<bool> visited(V, false);
        cout << "DFS (рекурсивный) от " << start << ": ";
        dfsRecursiveUtil(start, visited);
        cout << "\n";
    }

    // 2. Итеративный обход в глубину (DFS без рекурсии, через стек)
    void DFS_iterative(int start) const {
        if (isEmpty() || start < 0 || start >= V) {
            cout << "DFS невозможен: граф пуст или неверная вершина.\n";
            return;
        }
        vector<bool> visited(V, false);
        stack<int> st; 
        st.push(start);

        cout << "DFS (итеративный) от " << start << ": ";
        while (!st.empty()) {
            int v = st.top();
            st.pop();

            if (!visited[v]) {
                visited[v] = true;
                cout << v << " ";

                for (int i = (int)adj[v].size() - 1; i >= 0; i--) {
                    int to = adj[v][i].first;
                    if (!visited[to]) st.push(to);
                }
            }
        }
        cout << "\n";
    }

    // 3. Обход в ширину (BFS через очередь)
    void BFS(int start) const {
        if (isEmpty() || start < 0 || start >= V) {
            cout << "BFS невозможен: граф пуст или неверная вершина.\n";
            return;
        }
        vector<bool> visited(V, false);
        queue<int> q; 

        visited[start] = true; 
        q.push(start);

        cout << "BFS от " << start << ": ";
        while (!q.empty()) {
            int v = q.front(); 
            q.pop();
            cout << v << " ";

            for (const auto& edge : adj[v]) {
                int to = edge.first;
                if (!visited[to]) {
                    visited[to] = true; 
                    q.push(to);
                }
            }
        }
        cout << "\n";
    }

    // 4. Поиск кратчайшего пути (по количеству рёбер) через BFS
    vector<int> shortestPathBFS(int start, int end) const {
        if (isEmpty() || start < 0 || start >= V || end < 0 || end >= V) {
            return {};
        }

        vector<int> dist(V, -1); 
        vector<int> prev(V, -1); 
        queue<int> q;

        dist[start] = 0; 
        q.push(start);

        while (!q.empty()) {
            int v = q.front();
            q.pop();

            if (v == end) break; 

            for (const auto& edge : adj[v]) {
                int to = edge.first;
                if (dist[to] == -1) {          
                    dist[to] = dist[v] + 1;    
                    prev[to] = v;              
                    q.push(to);
                }
            }
        }

        vector<int> path;
        if (dist[end] == -1) return path; 

        for (int curr = end; curr != -1; curr = prev[curr]) {
            path.push_back(curr);
        }
        reverse(path.begin(), path.end());
        return path;
    }

    void printShortestPath(int start, int end) const {
        vector<int> path = shortestPathBFS(start, end);
        if (path.empty()) {
            cout << "Путь от " << start << " до " << end << " не существует.\n";
            return;
        }
        cout << "Кратчайший путь (BFS) от " << start << " до " << end << ": ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << " (рёбер: " << path.size() - 1 << ")\n";
    }

    // 5. Поиск всех компонент связности
    void findConnectedComponents() const {
        if (isEmpty()) {
            cout << "Граф пуст, компонент связности нет.\n";
            return;
        }

        // Создаём неориентированный список смежности, добавляя каждое ребро в обе стороны
        vector<vector<int>> undirected(V);
        for (int u = 0; u < V; u++) {
            for (const auto& edge : adj[u]) {
                int v = edge.first;
                undirected[u].push_back(v);
                undirected[v].push_back(u);
            }
        }

        vector<bool> visited(V, false);
        int count = 0; 

        cout << "Компоненты связности:\n";
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                vector<int> comp;
                componentDfs(i, undirected, visited, comp);
                sort(comp.begin(), comp.end());

                cout << "  Компонента " << ++count << ": { ";
                for (int v : comp) cout << v << " ";
                cout << "}\n";
            }
        }
        cout << "Всего компонент связности: " << count << "\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    Graph emptyGraph(0);
    emptyGraph.print();

    cout << "\n1. ОРИЕНТИРОВАННЫЙ ВЗВЕШЕННЫЙ ГРАФ\n";
    // Создаём граф на 7 вершин (0..6) из примера в методичке:
    // Вершины 0, 1, 2, 3 образуют первую группу, 4, 5, 6 — вторую.
    Graph g(7);

    // Добавляем рёбра первой компоненты: addEdge(откуда, куда, вес)
    g.addEdge(0, 1, 4);
    g.addEdge(1, 2, 2);
    g.addEdge(2, 3, 5);
    g.addEdge(0, 3, 10); // Прямое ребро 0 -> 3 (1 шаг, но большой вес 10)
    g.addEdge(1, 3, 7);  // Дополнительное ребро, которое мы удалим ниже

    // Добавляем рёбра второй компоненты
    g.addEdge(4, 5, 3);
    g.addEdge(4, 6, 8);
    g.addEdge(5, 6, 1);

    cout << "Список смежности (с весами):\n";
    g.print();

    // Демонстрация удаления ребра
    cout << "\nУдаляем ребро 1 -> 3:\n";
    g.removeEdge(1, 3);
    g.print();

    // Демонстрация обходов из вершины 0
    cout << "\n2. ОБХОДЫ ГРАФА (DFS и BFS)\n";
    g.DFS_recursive(0);
    g.DFS_iterative(0);
    g.BFS(0);

    // Демонстрация практических задач (Часть 3)
    cout << "\n3. ПРИМЕНЕНИЕ ОБХОДОВ\n";
    g.findConnectedComponents(); // Найдёт 2 компоненты: {0,1,2,3} и {4,5,6}
    cout << "\n";
    g.printShortestPath(0, 3);   // Выведет 0 -> 3 (1 ребро), так как BFS считает число шагов
    g.printShortestPath(0, 2);   // Выведет 0 -> 1 -> 2 (2 ребра)
    g.printShortestPath(0, 6);   // Выведет, что пути нет (вершины в разных компонентах)

    return 0;
}