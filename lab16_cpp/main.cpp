#include <iostream>
#include <string>
#include <vector>
#include <memory>

using namespace std;

// Базовый абстрактный класс (Вариант 7: Игровые персонажи)
class Character {
protected:
    string name;
    int health;
    int level;

public:
    Character(const string& n, int hp, int lvl)
        : name(n), health(hp), level(lvl) {
    }

    // Виртуальный деструктор обязателен для корректного удаления через базовый указатель
    virtual ~Character() {}

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual string getRole() const = 0;
    virtual int getDamage() const = 0;
    virtual void specialAction() const = 0;

    // Общий виртуальный метод вывода информации
    virtual void printInfo() const {
        cout << "Имя: " << name
            << " | Класс: " << getRole()
            << " | Уровень: " << level
            << " | Здоровье: " << health
            << " | Урон: " << getDamage() << "\n";
    }
};

// Производный класс 1: Воин
class Warrior : public Character {
private:
    int armor;

public:
    Warrior(const string& n, int hp, int lvl, int arm)
        : Character(n, hp, lvl), armor(arm) {
    }

    string getRole() const override { return "Воин"; }
    int getDamage() const override { return 15 + level * 5; }
    void specialAction() const override { slash(); }

    void slash() const {
        cout << name << " наносит мощный удар мечом! (броня: " << armor << ")\n";
    }
};

// Производный класс 2: Маг
class Mage : public Character {
private:
    int mana;

public:
    Mage(const string& n, int hp, int lvl, int mp)
        : Character(n, hp, lvl), mana(mp) {
    }

    string getRole() const override { return "Маг"; }
    int getDamage() const override { return 10 + level * 8; }
    void specialAction() const override { castSpell(); }

    void castSpell() const {
        cout << name << " запускает огненный шар! (мана: " << mana << ")\n";
    }
};

// Производный класс 3: Лучник
class Archer : public Character {
private:
    int arrows;

public:
    Archer(const string& n, int hp, int lvl, int arr)
        : Character(n, hp, lvl), arrows(arr) {
    }

    string getRole() const override { return "Лучник"; }
    int getDamage() const override { return 12 + level * 6; }
    void specialAction() const override { shoot(); }

    void shoot() const {
        cout << name << " выпускает точную стрелу! (стрел: " << arrows << ")\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "ЛР №16. Иерархия классов: Игровые персонажи (Вариант 7)\n\n";

    // Полиморфный контейнер указателей на базовый класс
    vector<unique_ptr<Character>> party;
    party.push_back(make_unique<Warrior>("Артас", 180, 5, 40));
    party.push_back(make_unique<Mage>("Джайна", 110, 6, 150));
    party.push_back(make_unique<Archer>("Сильвана", 130, 5, 30));

    cout << "1. Полиморфный вывод информации и действий отряда:\n";
    for (const auto& hero : party) {
        hero->printInfo();
        hero->specialAction();
    }

    cout << "\n2. Вызов специфичных методов через dynamic_cast:\n";
    for (const auto& hero : party) {
        if (auto* w = dynamic_cast<Warrior*>(hero.get())) {
            w->slash();
        }
        else if (auto* m = dynamic_cast<Mage*>(hero.get())) {
            m->castSpell();
        }
        else if (auto* a = dynamic_cast<Archer*>(hero.get())) {
            a->shoot();
        }
    }

    return 0;
}