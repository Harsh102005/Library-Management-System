#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class temp {
    string id, name, author, search;
    fstream file;

public:
    void addBook();
    void showAll();
    void extractBook();
};

void temp::addBook() {
    cin.ignore(); 

    cout << "\nEnter Book ID :: ";
    getline(cin, id);
    cout << "Enter Book Name :: ";
    getline(cin, name);
    cout << "Enter Book's Author Name :: ";
    getline(cin, author);

 
    if (id.find("cd") != string::npos || name.find("cd") != string::npos || author.find("cd") != string::npos) {
        cout << "Invalid input detected. Book not added.\n";
        return;
    }

    file.open("bookData.txt", ios::out | ios::app);
    if (!file) {
        cout << "Error opening file for writing.\n";
        return;
    }

    file << id << "*" << name << "*" << author << "\n";
    file.close();

    cout << "\nBook added successfully!\n";
}

void temp::showAll() {
    file.open("bookData.txt", ios::in);
    if (!file || file.peek() == EOF) {
        cout << "\nNo books found or file missing.\n";
        return;
    }

    cout << "\n\n";
    cout << "\tBook ID\t\tBook Name\t\tAuthor Name\n";
    cout << "------------------------------------------------------------\n";

    while (getline(file, id, '*') &&
           getline(file, name, '*') &&
           getline(file, author)) {
       
        if (id.substr(0, 2) == "cd") continue;

        cout << "\t" << id << "\t\t" << name << "\t\t" << author << "\n";
    }

    file.close();
}

void temp::extractBook() {
    cin.ignore();  
    cout << "\nEnter Book ID to search :: ";
    getline(cin, search);

    file.open("bookData.txt", ios::in);
    if (!file || file.peek() == EOF) {
        cout << "\nNo books found or file missing.\n";
        return;
    }

    bool found = false;
    while (getline(file, id, '*') &&
           getline(file, name, '*') &&
           getline(file, author)) {
        if (id == search) {
            cout << "\nBook Found:\n";
            cout << "----------------------------------------\n";
            cout << "Book ID     : " << id << "\n";
            cout << "Book Name   : " << name << "\n";
            cout << "Author Name : " << author << "\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nBook with ID '" << search << "' not found.\n";
    }

    file.close();
}

int main() {
    temp obj;
    char choice;

    do {
        cout << "\n----------------------------------\n";
        cout << "1 - Show All Books\n";
        cout << "2 - Extract Book\n";
        cout << "3 - Add Book (ADMIN)\n";
        cout << "4 - Exit\n";
        cout << "----------------------------------\n";
        cout << "Enter Your Choice :: ";
        cin >> choice;

        switch (choice) {
            case '1':
                obj.showAll();
                break;
            case '2':
                obj.extractBook();
                break;
            case '3':
                obj.addBook();
                break;
            case '4':
                cout << "Exiting program. Goodbye!\n";
                return 0;
            default:
                cout << "Invalid Choice...! Please try again.\n";
        }
    } while (true);

    return 0;
}
