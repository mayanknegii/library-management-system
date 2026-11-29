#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;
struct Book { int id; string title; string author; bool issued; };
vector<Book> books;
void save() {
    ofstream out("books.txt");
    if (!out) { cerr << "Could not save books.\n"; return; }
    for (const Book &b : books) out << b.id << '\n' << b.title << '\n' << b.author << '\n' << b.issued << '\n';
}
void load() {
    ifstream in("books.txt"); Book b;
    while (in >> b.id) {
        in.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(in,b.title) || !getline(in,b.author) || !(in >> b.issued)) break;
        books.push_back(b);
    }
}
int readNumber(const string &prompt) {
    int n; while (true) {
        cout << prompt;
        if (cin >> n) { cin.ignore(numeric_limits<streamsize>::max(),'\n'); return n; }
        if (cin.eof()) return -1;
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); cout << "Enter a number.\n";
    }
}
Book* findBook(int id) { for (Book &b : books) if (b.id == id) return &b; return nullptr; }
void show(const Book &b) { cout << b.id << " | " << b.title << " | " << b.author << " | " << (b.issued ? "Issued" : "Available") << '\n'; }
int main() {
    load();
    while (true) {
        cout << "\nLibrary Management System\n1. Add book\n2. List books\n3. Search by ID\n4. Issue book\n5. Return book\n6. Remove book\n0. Exit\n";
        int choice=readNumber("Choice: ");
        if (choice==0 || choice==-1) break;
        if (choice==2) { if (books.empty()) cout << "No books found.\n"; for (const Book &b:books) show(b); continue; }
        if (choice<1 || choice>6) { cout << "Invalid choice.\n"; continue; }
        int id=readNumber("Book ID: "); if (id<=0) { cout << "Invalid ID.\n"; continue; }
        Book *b=findBook(id);
        if (choice==1) {
            if (b) { cout << "ID already exists.\n"; continue; }
            Book book{id,"","",false}; cout << "Title: "; getline(cin,book.title); cout << "Author: "; getline(cin,book.author);
            if (book.title.empty() || book.author.empty()) { cout << "Title and author required.\n"; continue; }
            books.push_back(book); save(); cout << "Book added.\n"; continue;
        }
        if (!b) { cout << "Book not found.\n"; continue; }
        if (choice==3) show(*b);
        else if (choice==4) { if (b->issued) cout << "Already issued.\n"; else { b->issued=true; save(); cout << "Book issued.\n"; } }
        else if (choice==5) { if (!b->issued) cout << "Not issued.\n"; else { b->issued=false; save(); cout << "Book returned.\n"; } }
        else if (choice==6) { if (b->issued) { cout << "Return the book before removing it.\n"; continue; } for (auto it=books.begin();it!=books.end();++it) if (it->id==id) { books.erase(it); break; } save(); cout << "Book removed.\n"; }
    }
}
