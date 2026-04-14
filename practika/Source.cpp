#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

struct Item {
    string name;
    double weight;
    int price;

    Item(string n, double w, int p) : name(n), weight(w), price(p) {}

    virtual void print() = 0;
    virtual ~Item() {}
};

struct Armor : Item {
    int defense;

    Armor(string n, double w, int p, int def)
        : Item(n, w, p), defense(def) {
    }  // вызываем конструктор родителя

    void print() override {
        cout << "[Броня] " << name
            << " вес: " << weight
            << " цена: " << price
            << " защита: " << defense << "\n";
    }
};

struct Weapon : Item
{
    int damage;

    Weapon(string n, double w, int p, int dam) :
        Item(n, w, p), damage(dam) {
    }

    void print() override {
        cout << "[Оружие] " << name
            << " вес: " << weight
            << " цена: " << price
            << " Урон: " << damage << "\n";

    };
};

struct Potion : Item 
{
    int healAmount;

    Potion(string n, double w, int p, int heal) :
        Item(n, w, p), healAmount(heal){ }

    void print() override {
        cout << "[Хилка] " << name
            << " вес: " << weight
            << " цена: " << price
            << " Хилит: " << healAmount << "\n";
    }

};

class Inventory {
    vector<unique_ptr<Item>> items;

    Inventory() {}
    Inventory(const Inventory&) = delete;
    Inventory& operator = (const Inventory&) = delete;

public:
    static Inventory& getInstance() {
        static Inventory instance;
        return instance;
    }

    void addItem(unique_ptr<Item> item) {
        items.push_back(move(item));  // unique_ptr нельзя копировать — только move
    }

    void printAll() {
        for (auto& item : items) {
            item->print();  // вызываем print у каждого
        }
    }

    void sortByPrice() {
        sort(items.begin(), items.end(), [](const unique_ptr<Item>& a, const unique_ptr<Item>& b) {
            return a->price < b->price;  // по возрастанию цены
            });
    }


};



int main() {
    setlocale(LC_ALL, "Russian");

    Inventory& inv = Inventory::getInstance();

    // Добавляем предметы
    inv.addItem(make_unique<Weapon>("Меч", 5.0, 100, 35));
    inv.addItem(make_unique<Armor>("Щит", 8.0, 80, 20));
    inv.addItem(make_unique<Potion>("Зелье HP", 1.0, 30, 50));

    cout << "=== Инвентарь ===\n";
    inv.printAll();

    cout << "\n=== Отсортировано по цене ===\n";
    inv.sortByPrice();
    inv.printAll();
}
