#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

// ЧАСТЬ 1. AVL-ДЕРЕВО

struct AVLNode { //"Кирпичик-дерева"
    int key;
    int height;
    AVLNode* left; //потомки
    AVLNode* right;

    AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    AVLNode* root;

    int height(AVLNode* n) { return n ? n->height : 0; } // Получение высоты

    int balanceFactor(AVLNode* n) { //Вычисление перекоса узла
        return n ? height(n->left) - height(n->right) : 0;
    }

    void updateHeight(AVLNode* n) { // Пересчет высоты
        n->height = 1 + max(height(n->left), height(n->right));
    }

    AVLNode* rightRotate(AVLNode* y) { //Меняет местами родителя и ребенка
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* balance(AVLNode* node) { // Вызываем после вставки или удаления элемента
        if (!node) return nullptr;
        updateHeight(node);
        int bf = balanceFactor(node);

        if (bf > 1) {
            if (balanceFactor(node->left) < 0)
                node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (bf < -1) {
            if (balanceFactor(node->right) > 0)
                node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    AVLNode* insert(AVLNode* node, int key) { //Вставка
        if (!node) return new AVLNode(key);
        if (key < node->key) node->left = insert(node->left, key);
        else if (key > node->key) node->right = insert(node->right, key);
        else return node;
        return balance(node);
    }

    AVLNode* findMin(AVLNode* node) {
        while (node->left) node = node->left;
        return node;
    }

    AVLNode* remove(AVLNode* node, int key) { //Удаление
        if (!node) return nullptr;
        if (key < node->key) node->left = remove(node->left, key);
        else if (key > node->key) node->right = remove(node->right, key);
        else {
            if (!node->left || !node->right) {
                AVLNode* temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            AVLNode* temp = findMin(node->right);
            node->key = temp->key;
            node->right = remove(node->right, temp->key);
        }
        return balance(node);
    }

    bool search(AVLNode* node, int key) {
        if (!node) return false;
        if (key == node->key) return true;
        return key < node->key ? search(node->left, key) : search(node->right, key);
    }

    // Доп. задание: Поиск k-го наименьшего через in-order обход
    void findKth(AVLNode* node, int& k, int& result) {
        if (!node || k <= 0) return;
        findKth(node->left, k, result);
        k--;
        if (k == 0) {
            result = node->key;
            return;
        }
        findKth(node->right, k, result);
    } // л->к->п

    void printTree(AVLNode* node, int level = 0) {
        if (!node) return;
        printTree(node->right, level + 1);
        for (int i = 0; i < level; i++) cout << "    ";
        cout << node->key << " (bf=" << balanceFactor(node) << ")\n";
        printTree(node->left, level + 1);
    }

    void destroy(AVLNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    void insert(int key) { root = insert(root, key); }
    void remove(int key) { root = remove(root, key); }
    bool search(int key) { return search(root, key); }

    int kthSmallest(int k) {
        int result = -1;
        findKth(root, k, result);
        return result;
    }

    void print() { printTree(root); }
};

// ЧАСТЬ 2. ПРЕФИКСНОЕ ДЕРЕВО TRIE

class Trie {
private:
    struct TrieNode {
        TrieNode* children[26];
        bool isEndOfWord;

        TrieNode() : isEndOfWord(false) {
            for (int i = 0; i < 26; i++) children[i] = nullptr;
        }
    };

    TrieNode* root;

    void destroy(TrieNode* node) {
        if (!node) return;
        for (int i = 0; i < 26; i++) destroy(node->children[i]);
        delete node;
    }

public:
    Trie() : root(new TrieNode()) {}
    ~Trie() { destroy(root); }

    void insert(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!curr->children[idx]) curr->children[idx] = new TrieNode();
            curr = curr->children[idx];
        }
        curr->isEndOfWord = true;
    }

    bool search(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            int idx = ch - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return curr->isEndOfWord;
    }

    // Доп. задание: проверка, есть ли слово с заданным префиксом
    bool startsWith(const string& prefix) {
        TrieNode* curr = root;
        for (char ch : prefix) {
            int idx = ch - 'a';
            if (!curr->children[idx]) return false;
            curr = curr->children[idx];
        }
        return true;
    }
};

// ЧАСТЬ 3. ОБЫЧНОЕ BST ДЛЯ СРАВНЕНИЯ

class BST {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        Node(int k) : key(k), left(nullptr), right(nullptr) {}
    };
    Node* root;

public:
    BST() : root(nullptr) {}

    ~BST() {
        while (root) {
            if (root->left) {
                Node* l = root->left;
                root->left = l->right;
                l->right = root;
                root = l;
            }
            else {
                Node* r = root->right;
                delete root;
                root = r;
            }
        }
    }

    void insert(int key) {
        if (!root) { root = new Node(key); return; }
        Node* curr = root;
        while (true) {
            if (key < curr->key) {
                if (!curr->left) { curr->left = new Node(key); return; }
                curr = curr->left;
            }
            else if (key > curr->key) {
                if (!curr->right) { curr->right = new Node(key); return; }
                curr = curr->right;
            }
            else return;
        }
    }

    bool search(int key) {
        Node* curr = root;
        while (curr) {
            if (key == curr->key) return true;
            curr = key < curr->key ? curr->left : curr->right;
        }
        return false;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    // 1. Тест AVL-дерева
    cout << "1. AVL-ДЕРЕВО (Вариант 7)\n";
    AVLTree avl;
    for (int x : {10, 20, 30, 40, 50, 25}) avl.insert(x);
    avl.print();

    cout << "Поиск 25: " << (avl.search(25) ? "найден" : "не найден") << "\n";
    cout << "3-й наименьший элемент: " << avl.kthSmallest(3) << "\n";

    avl.remove(30);
    cout << "После удаления 30:\n";
    avl.print();

    // 2. Тест Trie
    cout << "\n2. ПРЕФИКСНОЕ ДЕРЕВО TRIE (Вариант 7)\n";
    Trie trie;
    trie.insert("cat");
    trie.insert("car");
    trie.insert("dog");

    cout << "search(\"car\"): " << (trie.search("car") ? "true" : "false") << "\n";
    cout << "search(\"ca\"): " << (trie.search("ca") ? "true" : "false") << "\n";
    cout << "startsWith(\"ca\"): " << (trie.startsWith("ca") ? "true" : "false") << "\n";
    cout << "startsWith(\"ba\"): " << (trie.startsWith("ba") ? "true" : "false") << "\n";

    // 3. Сравнительный анализ AVL vs BST
    cout << "\n3. СРАВНЕНИЕ AVL VS BST (мс)\n";
    mt19937 rng(42);
    for (int n : {1000, 5000, 10000}) {
        vector<int> data(n);
        for (int i = 0; i < n; i++) data[i] = i + 1;

        // Отсортированные (худший случай для BST)
        BST bstSort; AVLTree avlSort;
        auto t1 = high_resolution_clock::now();
        for (int x : data) bstSort.insert(x);
        auto t2 = high_resolution_clock::now();
        for (int x : data) avlSort.insert(x);
        auto t3 = high_resolution_clock::now();
        for (int x : data) bstSort.search(x);
        auto t4 = high_resolution_clock::now();
        for (int x : data) avlSort.search(x);
        auto t5 = high_resolution_clock::now();

        cout << "N=" << n << " (отсорт.) -> BST ins: " << duration<double, milli>(t2 - t1).count()
            << " мс, AVL ins: " << duration<double, milli>(t3 - t2).count()
            << " мс | BST search: " << duration<double, milli>(t4 - t3).count()
            << " мс, AVL search: " << duration<double, milli>(t5 - t4).count() << " мс\n";

        // Случайные
        shuffle(data.begin(), data.end(), rng);
        BST bstRand; AVLTree avlRand;
        t1 = high_resolution_clock::now();
        for (int x : data) bstRand.insert(x);
        t2 = high_resolution_clock::now();
        for (int x : data) avlRand.insert(x);
        t3 = high_resolution_clock::now();
        for (int x : data) bstRand.search(x);
        t4 = high_resolution_clock::now();
        for (int x : data) avlRand.search(x);
        t5 = high_resolution_clock::now();

        cout << "N=" << n << " (случайн.) -> BST ins: " << duration<double, milli>(t2 - t1).count()
            << " мс, AVL ins: " << duration<double, milli>(t3 - t2).count()
            << " мс | BST search: " << duration<double, milli>(t4 - t3).count()
            << " мс, AVL search: " << duration<double, milli>(t5 - t4).count() << " мс\n";
    }

    return 0;
}