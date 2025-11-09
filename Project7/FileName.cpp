#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <windows.h>
using namespace std;


struct Ingredient {
    string name;
    double quantity;
    double pricePerKg;
};

struct Dish {
    string name;
    string info;
    vector<pair<string, double>> ingredients; // ingredient adı + miqdarı (kq)
    double price;
    bool available = true;
};

struct User {
    string username;
    string password;
    double balance = 0;
};

// =========================================
// GLOBAL DATA
// =========================================
vector<Ingredient> sklad;
vector<Dish> menu;
vector<User> users;
double restaurantBudget = 1000;

// =========================================
// HELPER FUNCTIONS
// =========================================
void saveData() {
    ofstream file("data.txt");
    file << "Budget: " << restaurantBudget << endl;
    file << "Ingredients:" << endl;
    for (auto& i : sklad)
        file << i.name << " " << i.quantity << "kg " << i.pricePerKg << "azn/kg\n";
    file.close();
}

void wait() {
    cout << "\nDavam etmek uchun ENTER bas...";
    cin.ignore();
    cin.get();
}

// =========================================
// DEMO DATA
// =========================================
void loadDemoData() {
    // Demo ingredients
    sklad.push_back({ "Tavuk", 10, 8 });
    sklad.push_back({ "Yumurta", 20, 0.5 });
    sklad.push_back({ "Un", 50, 1.2 });
    sklad.push_back({ "Sut", 30, 1 });
    sklad.push_back({ "Pendir", 15, 6 });

    // Demo dishes
    Dish d1;
    d1.name = "Tavuklu Salat";
    d1.info = "Tavuk, terevez ve sous ile hazirlanir";
    d1.price = 12;
    d1.ingredients.push_back({ "Tavuk", 0.2 });
    d1.ingredients.push_back({ "Yumurta", 0.1 });
    d1.ingredients.push_back({ "Sut", 0.05 });
    menu.push_back(d1);

    Dish d2;
    d2.name = "Pendirli Omlet";
    d2.info = "Yumurta ve pendir ile hazirlanir";
    d2.price = 8;
    d2.ingredients.push_back({ "Yumurta", 0.2 });
    d2.ingredients.push_back({ "Pendir", 0.1 });
    menu.push_back(d2);

    Dish d3;
    d3.name = "Gogal";
    d3.info = "Un, sut ve pendir ile hazirlanir";
    d3.price = 5;
    d3.ingredients.push_back({ "Un", 0.1 });
    d3.ingredients.push_back({ "Sut", 0.1 });
    d3.ingredients.push_back({ "Pendir", 0.05 });
    menu.push_back(d3);
}

// =========================================
// ADMIN PANEL
// =========================================
void addIngredient() {
    Ingredient ing;
    cout << "Inqrediyent adi: ";
    cin >> ing.name;
    cout << "Miqdar (kq): ";
    cin >> ing.quantity;
    cout << "1 kq qiymet: ";
    cin >> ing.pricePerKg;

    double cost = ing.quantity * ing.pricePerKg;
    if (restaurantBudget >= cost) {
        sklad.push_back(ing);
        restaurantBudget -= cost;
        cout << "Sklada elave olundu. Xerc: " << cost << " azn\n";
    }
    else {
        cout << "Kifayet qeder budce yoxdur!\n";
    }
    saveData();
}

void addDish() {
    Dish d;
    cin.ignore(); // temizle \n qalıqlarını
    cout << "Yemeyin adi: ";
    getline(cin, d.name);
    cout << "Haqqinda melumat: ";
    getline(cin, d.info);
    cout << "Qiymeti: ";
    cin >> d.price;
    int n;
    cout << "Nece inqrediyent olacaq?: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        string iname;
        double qty;
        cout << "Inqrediyent adi: ";
        cin >> iname;
        cout << "Miqdar (kq): ";
        cin >> qty;
        d.ingredients.push_back({ iname, qty });
    }

    menu.push_back(d);
    cout << "Yemek menuya elave olundu! User panelinde derhal gorunecek.\n";
    saveData();
}

void showStats() {
    cout << "\n==== STATISTIKA ====\n";
    cout << "Budce: " << restaurantBudget << " azn\n";
    cout << "Sklad inqrediyentleri:\n";
    for (auto& i : sklad)
        cout << "- " << i.name << ": " << i.quantity << " kq\n";
    wait();
}

void adminPanel() {
    string adminPass;
    cout << "Admin Panel ucun sifre daxil edin: ";
    cin >> adminPass;

    if (adminPass != "aga1234") {
        cout << "Yanlis sifre! Giriş qadağan edildi.\n";
        wait();
        return;
    }

    int choice;
    do {
        system("cls");
        cout << "===== ADMIN PANEL =====\n";
        cout << "1. Yeni inqrediyent elave et\n";
        cout << "2. Yeni yemek elave et\n";
        cout << "3. Statistikaya bax\n";
        cout << "0. Cixis\nSecim: ";
        cin >> choice;

        switch (choice) {
        case 1: addIngredient(); break;
        case 2: addDish(); break;
        case 3: showStats(); break;
        }
    } while (choice != 0);
}

// =========================================
// USER PANEL
// =========================================
void registerUser() {
    User u;
    cout << "Yeni istifadeci adi: ";
    cin >> u.username;
    cout << "Sifre: ";
    cin >> u.password;
    users.push_back(u);
    cout << "Qeydiyyat ugurla tamamlandi!\n";
}

User* loginUser() {
    string uname, pass;
    cout << "Istifadeci adi: ";
    cin >> uname;
    cout << "Sifre: ";
    cin >> pass;

    for (auto& u : users) {
        if (u.username == uname && u.password == pass)
            return &u;
    }
    cout << "Yanlis melumat!\n";
    return nullptr;
}

void showMenu() {
    cout << "\n===== MENU =====\n";
    if (menu.empty()) {
        cout << "Menu hal-hazirda bosdur!\n";
        return;
    }
    for (int i = 0; i < menu.size(); i++) {
        if (menu[i].available)
            cout << i + 1 << ". " << menu[i].name << " - " << menu[i].price << " azn\n";
    }
}

void orderFood(User* u) {
    vector<Dish> basket;
    int choice;
    do {
        system("cls");
        showMenu();
        cout << "\nSifarish etmek istediyiniz yemeyin nomresini daxil edin (0 - tamamla): ";
        cin >> choice;
        if (choice > 0 && choice <= menu.size())
            basket.push_back(menu[choice - 1]);
    } while (choice != 0);

    double total = 0;
    for (auto& d : basket) total += d.price;
    cout << "Umumi mebleg: " << total << " azn\n";
    restaurantBudget += total;
    cout << "Sifarish tamamlandi!\n";
    saveData();
    wait();
}

void userPanel() {
    int choice;
    User* current = nullptr;

    while (!current) {
        system("cls");
        cout << "1. Qeydiyyat\n2. Girish\n0. Cixish\nSecim: ";
        cin >> choice;
        if (choice == 1) registerUser();
        else if (choice == 2) current = loginUser();
        else return;
    }

    do {
        system("cls");
        cout << "===== USER PANEL =====\n";
        cout << "1. Menuya bax\n";
        cout << "2. Yemek sifarish et\n";
        cout << "0. Cixish\nSecim: ";
        cin >> choice;
        switch (choice) {
        case 1: showMenu(); wait(); break;
        case 2: orderFood(current); break;
        }
    } while (choice != 0);
}

// =========================================
// MAIN MENU
// =========================================
int main() {
    loadDemoData(); // demo menyu ve inqrediyentler yuklenir

    int secim;
    do {
        system("cls");
        cout << "===== RESTORAN SISTEMI =====\n";
        cout << "1. Admin Panel\n";
        cout << "2. User Panel\n";
        cout << "0. Cixis\nSecim: ";
        cin >> secim;

        switch (secim) {
        case 1: adminPanel(); break;
        case 2: userPanel(); break;
        }
    } while (secim != 0);

    cout << "Program bitdi.\n";
    return 0;
}
