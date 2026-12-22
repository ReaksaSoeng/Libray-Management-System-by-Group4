
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdio>
using namespace std;

struct Book {
    int id;
    string name;
    int status;
};

string getDate() {
    time_t now = time(0);
    tm *t = localtime(&now);
    char date[20];

    strftime(date, sizeof(date), "%Y-%m-%d", t);
    return date;
}

void addBook() {
    Book b;

    cout << "Enter Book ID: ";
    cin >> b.id;
    cin.ignore();

    cout << "Enter Book Name: ";
    getline(cin, b.name);

    ifstream check("books.txt");
    Book old;
    bool exists = false;

    while (check >> old.id) {
        check.ignore();
        getline(check, old.name, '|');
        check >> old.status;
        check.ignore();

        if (old.id == b.id) {
            exists = true;
            break;
        }
    }
    check.close();

    if (exists) {
        cout << "Book ID already exists!\n";
        return;
    }

    ofstream file("books.txt", ios::app);
    file << b.id << "|" << b.name << "|0\n";
    file.close();

    cout << "Book added successfully!\n";
}

void displayBooks() {
    ifstream file("books.txt");

    int id, status;
    string name;

    cout << "\n===== BOOK LIST =====\n";

    while (file >> id) {
        file.ignore();
        getline(file, name, '|');
        file >> status;
        file.ignore();

        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nStatus: "
             << (status == 0 ? "Available" : "Borrowed");
        cout << "\n-------------------\n";
    }

    file.close();
}

void searchBook() {
    int searchID, id, status;
    string name;
    bool found = false;

    cout << "Enter Book ID: ";
    cin >> searchID;

    ifstream file("books.txt");

    while (file >> id) {
        file.ignore();
        getline(file, name, '|');
        file >> status;
        file.ignore();

        if (id == searchID) {
            cout << "\nBook found!";
            cout << "\nID: " << id;
            cout << "\nName: " << name;
            cout << "\nStatus: "
                 << (status == 0 ? "Available" : "Borrowed");
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Book not found!\n";
}

void updateStatus(int searchID, int newStatus) {
    ifstream file("books.txt");
    ofstream temp("temp.txt");

    int id, status;
    string name;
    bool found = false;

    while (file >> id) {
        file.ignore();
        getline(file, name, '|');
        file >> status;
        file.ignore();

        if (id == searchID) {
            found = true;

            if (status == newStatus) {
                cout << "Invalid operation!\n";
            } else {
                status = newStatus;
            }
        }

        temp << id << "|" << name << "|" << status << "\n";
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found) {
        cout << "Book not found!\n";
        return;
    }

    ifstream historyCheck("borrow.txt", ios::app);
    historyCheck.close();

    ofstream history("borrow.txt", ios::app);

    history << searchID << "|"
            << (newStatus == 1 ? "BORROW" : "RETURN")
            << "|" << getDate() << "\n";

    history.close();

    cout << "Operation completed!\n";
}

void viewHistory() {
    ifstream file("borrow.txt");
    string line;

    cout << "\n===== BORROW HISTORY =====\n";

    while (getline(file, line))
        cout << line << endl;

    file.close();
}

int main() {
    int choice, id;

    do {
        cout << "\n==============================";
        cout << "\n LIBRARY MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search Book";
        cout << "\n4. Borrow Book";
        cout << "\n5. Return Book";
        cout << "\n6. View History";
        cout << "\n0. Exit";
        cout << "\n==============================";
        cout << "\nChoose: ";

        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                cout << "Enter Book ID: ";
                cin >> id;
                updateStatus(id, 1);
                break;

            case 5:
                cout << "Enter Book ID: ";
                cin >> id;
                updateStatus(id, 0);
                break;

            case 6:
                viewHistory();
                break;

            case 0:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

