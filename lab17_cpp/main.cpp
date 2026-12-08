#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <limits>
#include <iomanip>

using namespace std;

// Базовый абстрактный класс (Вариант 7: Студенты)
class Student {
protected:
    string name;
    string faculty;
    int course;
    double gpa;

public:
    Student() : name(""), faculty(""), course(1), gpa(0.0) {}
    Student(const string& n, const string& f, int c, double g)
        : name(n), faculty(f), course(c), gpa(g) {
    }

    // Виртуальный деструктор обязателен для корректного полиморфного удаления
    virtual ~Student() {}

    string getName() const { return name; }
    string getFaculty() const { return faculty; }
    int getCourse() const { return course; }
    double getGpa() const { return gpa; }

    virtual string getType() const = 0;
    virtual void printInfo() const = 0;
    virtual void saveToFile(ofstream& out) const = 0;
    virtual void loadFromFile(ifstream& in) = 0;
};

// Производный класс 1: Бакалавр
class Bachelor : public Student {
private:
    string specialization;

public:
    Bachelor() : Student(), specialization("") {}
    Bachelor(const string& n, const string& f, int c, double g, const string& spec)
        : Student(n, f, c, g), specialization(spec) {
    }

    string getType() const override { return "Бакалавр"; }

    void printInfo() const override {
        cout << "[" << getType() << "] " << name
            << " | Факультет: " << faculty
            << " | Курс: " << course
            << " | Средний балл: " << fixed << setprecision(2) << gpa
            << " | Профиль: " << specialization << "\n";
    }

    void saveToFile(ofstream& out) const override {
        out << "Bachelor\n"
            << name << "\n"
            << faculty << "\n"
            << course << "\n"
            << gpa << "\n"
            << specialization << "\n";
    }

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        getline(in, faculty);
        in >> course >> gpa;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, specialization);
    }
};

// Производный класс 2: Магистр
class Master : public Student {
private:
    string thesisTopic;

public:
    Master() : Student(), thesisTopic("") {}
    Master(const string& n, const string& f, int c, double g, const string& topic)
        : Student(n, f, c, g), thesisTopic(topic) {
    }

    string getType() const override { return "Магистр"; }

    void printInfo() const override {
        cout << "[" << getType() << "] " << name
            << " | Факультет: " << faculty
            << " | Курс: " << course
            << " | Средний балл: " << fixed << setprecision(2) << gpa
            << " | Диссертация: " << thesisTopic << "\n";
    }

    void saveToFile(ofstream& out) const override {
        out << "Master\n"
            << name << "\n"
            << faculty << "\n"
            << course << "\n"
            << gpa << "\n"
            << thesisTopic << "\n";
    }

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        getline(in, faculty);
        in >> course >> gpa;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, thesisTopic);
    }
};

// Производный класс 3: Аспирант
class Postgraduate : public Student {
private:
    string advisor;

public:
    Postgraduate() : Student(), advisor("") {}
    Postgraduate(const string& n, const string& f, int c, double g, const string& adv)
        : Student(n, f, c, g), advisor(adv) {
    }

    string getType() const override { return "Аспирант"; }

    void printInfo() const override {
        cout << "[" << getType() << "] " << name
            << " | Факультет: " << faculty
            << " | Курс: " << course
            << " | Средний балл: " << fixed << setprecision(2) << gpa
            << " | Науч. рук.: " << advisor << "\n";
    }

    void saveToFile(ofstream& out) const override {
        out << "Postgraduate\n"
            << name << "\n"
            << faculty << "\n"
            << course << "\n"
            << gpa << "\n"
            << advisor << "\n";
    }

    void loadFromFile(ifstream& in) override {
        getline(in, name);
        getline(in, faculty);
        in >> course >> gpa;
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(in, advisor);
    }
};

// Вспомогательные функции безопасного ввода с генерацией исключений
int readInt(const string& prompt, int minVal, int maxVal) {
    int value;
    cout << prompt;
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("введено не число");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (value < minVal || value > maxVal) {
        throw out_of_range("значение должно быть в диапазоне [" +
            to_string(minVal) + ", " + to_string(maxVal) + "]");
    }
    return value;
}

double readDouble(const string& prompt, double minVal, double maxVal) {
    double value;
    cout << prompt;
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("введено не число");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (value < minVal || value > maxVal) {
        throw out_of_range("значение должно быть в диапазоне [0.0, 5.0]");
    }
    return value;
}

string readLineNonEmpty(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    if (s.empty()) {
        throw invalid_argument("строка не может быть пустой");
    }
    return s;
}

// Класс-контейнер для управления коллекцией студентов
class StudentSystem {
private:
    vector<unique_ptr<Student>> students;

    void ensureNotEmpty() const {
        if (students.empty()) {
            throw logic_error("коллекция студентов пуста");
        }
    }

public:
    // Быстрое заполнение тестовыми данными для демонстрации
    void loadDemoData() {
        students.clear();
        students.push_back(make_unique<Bachelor>("Иванов Алексей", "ПИЖ", 2, 4.45, "Программная инженерия"));
        students.push_back(make_unique<Master>("Смирнова Мария", "ИВТ", 1, 4.90, "Нейронные сети"));
        students.push_back(make_unique<Postgraduate>("Петров Дмитрий", "ПИЖ", 3, 4.75, "проф. Соколов А.В."));
        students.push_back(make_unique<Bachelor>("Кузнецова Анна", "ИВТ", 4, 4.10, "Веб-разработка"));
        cout << "Загружены тестовые данные (4 студента).\n";
    }

    void addStudent(int type) {
        string name = readLineNonEmpty("Введите ФИО: ");
        string faculty = readLineNonEmpty("Введите факультет: ");
        int maxCourse = (type == 1) ? 4 : (type == 2 ? 2 : 4);
        int course = readInt("Введите курс (1-" + to_string(maxCourse) + "): ", 1, maxCourse);
        double gpa = readDouble("Введите средний балл (0.0-5.0): ", 0.0, 5.0);

        if (type == 1) {
            string spec = readLineNonEmpty("Введите профиль обучения: ");
            students.push_back(make_unique<Bachelor>(name, faculty, course, gpa, spec));
        }
        else if (type == 2) {
            string topic = readLineNonEmpty("Введите тему диссертации: ");
            students.push_back(make_unique<Master>(name, faculty, course, gpa, topic));
        }
        else {
            string adv = readLineNonEmpty("Введите научного руководителя: ");
            students.push_back(make_unique<Postgraduate>(name, faculty, course, gpa, adv));
        }
        cout << "Студент успешно добавлен.\n";
    }

    void showAll() const {
        ensureNotEmpty();
        cout << "\nСписок студентов (" << students.size() << "):\n";
        for (size_t i = 0; i < students.size(); i++) {
            cout << i << ". ";
            students[i]->printInfo();
        }
    }

    void removeByIndex(int index) {
        ensureNotEmpty();
        if (index < 0 || index >= static_cast<int>(students.size())) {
            throw out_of_range("индекс " + to_string(index) + " вне диапазона (0-" +
                to_string(students.size() - 1) + ")");
        }
        students.erase(students.begin() + index);
        cout << "Студент с индексом " << index << " удалён.\n";
    }

    // Сортировка (Вариант 7: средний балл, курс, имя)
    void sortByGpa() {
        ensureNotEmpty();
        sort(students.begin(), students.end(),
            [](const unique_ptr<Student>& a, const unique_ptr<Student>& b) {
                return a->getGpa() > b->getGpa();
            });
        cout << "Отсортировано по среднему баллу (по убыванию).\n";
        showAll();
    }

    void sortByCourse() {
        ensureNotEmpty();
        sort(students.begin(), students.end(),
            [](const unique_ptr<Student>& a, const unique_ptr<Student>& b) {
                return a->getCourse() < b->getCourse();
            });
        cout << "Отсортировано по курсу (по возрастанию).\n";
        showAll();
    }

    void sortByName() {
        ensureNotEmpty();
        sort(students.begin(), students.end(),
            [](const unique_ptr<Student>& a, const unique_ptr<Student>& b) {
                return a->getName() < b->getName();
            });
        cout << "Отсортировано по имени (по алфавиту).\n";
        showAll();
    }

    // Поиск (Вариант 7: имя, курс, факультет)
    void findByName(const string& query) const {
        ensureNotEmpty();
        bool found = false;
        for (const auto& s : students) {
            if (s->getName().find(query) != string::npos) {
                s->printInfo();
                found = true;
            }
        }
        if (!found) cout << "Студенты с именем \"" << query << "\" не найдены.\n";
    }

    void findByCourse(int course) const {
        ensureNotEmpty();
        bool found = false;
        for (const auto& s : students) {
            if (s->getCourse() == course) {
                s->printInfo();
                found = true;
            }
        }
        if (!found) cout << "Студенты " << course << " курса не найдены.\n";
    }

    void findByFaculty(const string& faculty) const {
        ensureNotEmpty();
        bool found = false;
        for (const auto& s : students) {
            if (s->getFaculty() == faculty) {
                s->printInfo();
                found = true;
            }
        }
        if (!found) cout << "Студенты факультета \"" << faculty << "\" не найдены.\n";
    }

    // Сериализация в текстовый файл
    void saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) {
            throw runtime_error("не удалось открыть файл \"" + filename + "\" для записи");
        }
        out << students.size() << "\n";
        for (const auto& s : students) {
            s->saveToFile(out);
        }
        if (out.fail()) {
            throw runtime_error("ошибка при записи данных в файл \"" + filename + "\"");
        }
        cout << "Данные сохранены в файл \"" << filename << "\".\n";
    }

    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) {
            throw runtime_error("не удалось открыть файл \"" + filename + "\" для чтения");
        }
        int count = 0;
        if (!(in >> count) || count < 0) {
            throw runtime_error("некорректный формат файла \"" + filename + "\"");
        }
        in.ignore(numeric_limits<streamsize>::max(), '\n');

        vector<unique_ptr<Student>> loaded;
        for (int i = 0; i < count; i++) {
            string type;
            getline(in, type);
            unique_ptr<Student> st;
            if (type == "Bachelor") st = make_unique<Bachelor>();
            else if (type == "Master") st = make_unique<Master>();
            else if (type == "Postgraduate") st = make_unique<Postgraduate>();
            else throw runtime_error("неизвестный тип студента в файле: " + type);

            st->loadFromFile(in);
            loaded.push_back(move(st));
        }

        students = move(loaded);
        cout << "Загружено студентов из файла \"" << filename << "\": " << students.size() << "\n";
    }

    void clear() {
        students.clear();
        cout << "Коллекция очищена.\n";
    }
};

void printMenu() {
    cout << "\nМеню системы учёта студентов (Вариант 7):\n"
        << "1. Добавить бакалавра\n"
        << "2. Добавить магистра\n"
        << "3. Добавить аспиранта\n"
        << "4. Показать всех студентов\n"
        << "5. Удалить студента по индексу\n"
        << "6. Сортировать по среднему баллу\n"
        << "7. Сортировать по курсу\n"
        << "8. Сортировать по имени\n"
        << "9. Найти по имени\n"
        << "10. Найти по курсу\n"
        << "11. Найти по факультету\n"
        << "12. Сохранить в файл (students.txt)\n"
        << "13. Загрузить из файла (students.txt)\n"
        << "14. Заполнить тестовыми данными\n"
        << "15. Очистить коллекцию\n"
        << "0. Выход\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    StudentSystem system;
    int choice = -1;

    cout << "ЛР №17. Мини-проект: Система учёта студентов (Вариант 7)\n";

    while (choice != 0) {
        printMenu();
        try {
            choice = readInt("Выберите действие (0-15): ", 0, 15);

            switch (choice) {
            case 1: system.addStudent(1); break;
            case 2: system.addStudent(2); break;
            case 3: system.addStudent(3); break;
            case 4: system.showAll(); break;
            case 5: {
                int idx = readInt("Введите индекс для удаления: ", -100, 10000);
                system.removeByIndex(idx);
                break;
            }
            case 6: system.sortByGpa(); break;
            case 7: system.sortByCourse(); break;
            case 8: system.sortByName(); break;
            case 9: {
                string q = readLineNonEmpty("Введите имя или его часть: ");
                system.findByName(q);
                break;
            }
            case 10: {
                int c = readInt("Введите курс (1-4): ", 1, 4);
                system.findByCourse(c);
                break;
            }
            case 11: {
                string f = readLineNonEmpty("Введите факультет: ");
                system.findByFaculty(f);
                break;
            }
            case 12: system.saveToFile("students.txt"); break;
            case 13: system.loadFromFile("students.txt"); break;
            case 14: system.loadDemoData(); break;
            case 15: system.clear(); break;
            case 0: cout << "Выход из программы.\n"; break;
            }
        }
        catch (const runtime_error& e) {
            cerr << "Ошибка файла: " << e.what() << "\n";
        }
        catch (const out_of_range& e) {
            cerr << "Ошибка диапазона: " << e.what() << "\n";
        }
        catch (const invalid_argument& e) {
            cerr << "Ошибка ввода: " << e.what() << "\n";
        }
        catch (const logic_error& e) {
            cerr << "Логическая ошибка: " << e.what() << "\n";
        }
        catch (const exception& e) {
            cerr << "Ошибка: " << e.what() << "\n";
        }
    }

    return 0;
}