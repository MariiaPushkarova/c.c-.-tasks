#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

// =====================================================
// Клас Person
// =====================================================

class Person {

protected:

    string name;
    unsigned byear;

public:

    // Введення
    virtual int input() {

        cout << "Прізвище: ";
        cin >> name;

        cout << "Рік народження: ";
        cin >> byear;

        return 1;
    }

    // Виведення
    virtual void show() {

        cout << "Прізвище: "
            << name << endl;

        cout << "Рік народження: "
            << byear << endl;
    }

    string getName() {

        return name;
    }

    // Перевантаження >>
    friend istream& operator>>(
        istream& in,
        Person& p);

    // Перевантаження <<
    friend ostream& operator<<(
        ostream& out,
        Person& p);
};

// operator >>
istream& operator>>(
    istream& in,
    Person& p) {

    cout << "Прізвище: ";
    in >> p.name;

    cout << "Рік народження: ";
    in >> p.byear;

    return in;
}

// operator <<
ostream& operator<<(
    ostream& out,
    Person& p) {

    out << "Прізвище: "
        << p.name
        << endl;

    out << "Рік народження: "
        << p.byear
        << endl;

    return out;
}

// =====================================================
// Клас FriendPerson (Знайомий)
// =====================================================

class FriendPerson : public Person {

private:

    string phone;

public:

    int input() override {

        Person::input();

        cout << "Телефон: ";
        cin >> phone;

        return 1;
    }

    void show() override {

        Person::show();

        cout << "Телефон: "
            << phone
            << endl;
    }

    string getPhone() {

        return phone;
    }

    void setPhone(string p) {

        phone = p;
    }

    // Запис у файл
    void writeToFile(ofstream& fout) {

        fout << name << endl;
        fout << byear << endl;
        fout << phone << endl;
    }

    // Зчитування з файлу
    void readFromFile(ifstream& fin) {

        fin >> name;
        fin >> byear;
        fin >> phone;
    }
};

// =====================================================
// Клас PhoneBook
// =====================================================

class PhoneBook {

private:

    FriendPerson people[100];

    int count;

    string fileName;

public:

    PhoneBook(string fn) {

        count = 0;

        fileName = fn;

        load();
    }

    // Завантаження з файлу
    void load() {

        ifstream fin(fileName);

        if (!fin)
            return;

        fin >> count;

        for (int i = 0; i < count; i++) {

            people[i].readFromFile(fin);
        }

        fin.close();
    }

    // Збереження у файл
    void save() {

        ofstream fout(fileName);

        fout << count << endl;

        for (int i = 0; i < count; i++) {

            people[i].writeToFile(fout);
        }

        fout.close();
    }

    // Додати знайомого
    void addPerson() {

        if (count >= 100) {

            cout << "Довідник заповнений!"
                << endl;

            return;
        }

        people[count].input();

        count++;

        save();
    }

    // Пошук телефону
    void findPhone() {

        string s;

        cout << "Введіть прізвище: ";
        cin >> s;

        for (int i = 0; i < count; i++) {

            if (people[i].getName() == s) {

                cout << "Телефон: "
                    << people[i].getPhone()
                    << endl;

                return;
            }
        }

        cout << "Не знайдено."
            << endl;
    }

    // Заміна телефону
    void replacePhone() {

        string s;

        cout << "Прізвище: ";
        cin >> s;

        for (int i = 0; i < count; i++) {

            if (people[i].getName() == s) {

                string newPhone;

                cout << "Новий телефон: ";
                cin >> newPhone;

                people[i].setPhone(newPhone);

                save();

                cout << "Телефон змінено."
                    << endl;

                return;
            }
        }

        cout << "Не знайдено."
            << endl;
    }

    // Вивести довідник
    void showAll() {

        for (int i = 0; i < count; i++) {

            cout << endl;

            people[i].show();
        }
    }
};

// =====================================================
// MAIN
// =====================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    PhoneBook pb("phonebook.txt");

    int choice;

    do {

        cout << "\n===== ТЕЛЕФОННИЙ ДОВІДНИК =====\n";

        cout << "1 - Додати знайомого\n";
        cout << "2 - Пошук телефону\n";
        cout << "3 - Замінити телефон\n";
        cout << "4 - Показати всіх\n";
        cout << "0 - Вихід\n";

        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {

        case 1:
            pb.addPerson();
            break;

        case 2:
            pb.findPhone();
            break;

        case 3:
            pb.replacePhone();
            break;

        case 4:
            pb.showAll();
            break;
        }

    } while (choice != 0);

    return 0;
}