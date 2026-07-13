/*
 * ==========================================================
 *  LIBRARY MANAGEMENT SYSTEM
 *  Language : C++
 *  Concepts : OOP (Classes, Encapsulation, Inheritance-ready design)
 *             DSA (Custom Singly Linked List + Hash Table for O(1) lookup)
 *             File Handling (persists data between runs)
 *  Author   : Barakat Ahmad
 * ==========================================================
 *
 *  Data structures used:
 *  1. Custom Singly Linked List -> stores Book records (insert/delete O(1)
 *     at head, traversal O(n))
 *  2. Hash Table (unordered_map<string, Node*>) -> maps ISBN -> linked
 *     list node pointer, giving O(1) average lookup for issue/return/search
 *     by ISBN instead of scanning the whole list every time.
 *
 *  Files created (in the working directory):
 *     books.txt   -> persisted book records
 *     members.txt -> persisted member records
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

// ---------------------------------------------------------
// Book: represents a single library book (OOP - encapsulation)
// ---------------------------------------------------------
class Book {
public:
    string isbn;
    string title;
    string author;
    bool   isIssued;
    string issuedToId;   // member id who currently holds the book (empty if none)

    Book() : isIssued(false) {}
    Book(string isbn_, string title_, string author_, bool issued = false, string issuedTo = "")
        : isbn(isbn_), title(title_), author(author_), isIssued(issued), issuedToId(issuedTo) {}

    void display() const {
        cout << left << setw(12) << isbn
             << setw(28) << title
             << setw(18) << author
             << setw(10) << (isIssued ? "Issued" : "Available")
             << (isIssued ? ("(to: " + issuedToId + ")") : "")
             << "\n";
    }
};

// ---------------------------------------------------------
// Node: linked list node holding a Book (DSA)
// ---------------------------------------------------------
struct Node {
    Book book;
    Node* next;
    Node(const Book& b) : book(b), next(nullptr) {}
};

// ---------------------------------------------------------
// Member: represents a library member (OOP - encapsulation)
// ---------------------------------------------------------
class Member {
public:
    string id;
    string name;
    vector<string> borrowedIsbns;   // ISBNs currently borrowed

    Member() {}
    Member(string id_, string name_) : id(id_), name(name_) {}

    void display() const {
        cout << left << setw(10) << id << setw(20) << name
             << "Books held: " << borrowedIsbns.size() << "\n";
    }
};

// ---------------------------------------------------------
// Library: manages the linked list of books + hash table index
// and the member records. Core OOP class tying everything together.
// ---------------------------------------------------------
class Library {
private:
    Node* head;                                  // head of the book linked list
    unordered_map<string, Node*> isbnIndex;       // hash table: ISBN -> Node* (O(1) lookup)
    unordered_map<string, Member> members;        // hash table: memberId -> Member

    const string BOOKS_FILE   = "books.txt";
    const string MEMBERS_FILE = "members.txt";

public:
    Library() : head(nullptr) {
        loadBooks();
        loadMembers();
    }

    ~Library() {
        saveBooks();
        saveMembers();
        // free linked list memory
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    // ---------------- Book operations ----------------

    void addBook(const Book& b) {
        if (isbnIndex.count(b.isbn)) {
            cout << "A book with this ISBN already exists.\n";
            return;
        }
        Node* n = new Node(b);
        n->next = head;      // insert at head -> O(1)
        head = n;
        isbnIndex[b.isbn] = n;
        cout << "Book added successfully.\n";
    }

    void removeBook(const string& isbn) {
        if (!isbnIndex.count(isbn)) {
            cout << "Book not found.\n";
            return;
        }
        Node* prev = nullptr;
        Node* cur = head;
        while (cur && cur->book.isbn != isbn) {
            prev = cur;
            cur = cur->next;
        }
        if (!cur) return; // shouldn't happen since index says it exists
        if (prev) prev->next = cur->next;
        else head = cur->next;
        isbnIndex.erase(isbn);
        delete cur;
        cout << "Book removed successfully.\n";
    }

    void displayAllBooks() const {
        if (!head) { cout << "No books in the library yet.\n"; return; }
        cout << left << setw(12) << "ISBN" << setw(28) << "Title"
             << setw(18) << "Author" << setw(10) << "Status" << "\n";
        cout << string(70, '-') << "\n";
        Node* cur = head;
        while (cur) {
            cur->book.display();
            cur = cur->next;
        }
    }

    // O(1) average lookup via hash table instead of O(n) linked list scan
    Book* findByIsbn(const string& isbn) {
        auto it = isbnIndex.find(isbn);
        if (it == isbnIndex.end()) return nullptr;
        return &(it->second->book);
    }

    void searchByTitleOrAuthor(const string& keyword) const {
        bool found = false;
        Node* cur = head;
        cout << left << setw(12) << "ISBN" << setw(28) << "Title"
             << setw(18) << "Author" << setw(10) << "Status" << "\n";
        cout << string(70, '-') << "\n";
        while (cur) {
            if (cur->book.title.find(keyword) != string::npos ||
                cur->book.author.find(keyword) != string::npos) {
                cur->book.display();
                found = true;
            }
            cur = cur->next;
        }
        if (!found) cout << "No matching books found.\n";
    }

    // ---------------- Member operations ----------------

    void addMember(const string& id, const string& name) {
        if (members.count(id)) {
            cout << "Member ID already exists.\n";
            return;
        }
        members[id] = Member(id, name);
        cout << "Member registered successfully.\n";
    }

    void displayAllMembers() const {
        if (members.empty()) { cout << "No members registered yet.\n"; return; }
        cout << left << setw(10) << "ID" << setw(20) << "Name" << "Books\n";
        cout << string(40, '-') << "\n";
        for (const auto& p : members) p.second.display();
    }

    // ---------------- Issue / Return ----------------

    void issueBook(const string& isbn, const string& memberId) {
        Book* b = findByIsbn(isbn);
        if (!b) { cout << "Book not found.\n"; return; }
        if (b->isIssued) { cout << "Book is already issued.\n"; return; }
        if (!members.count(memberId)) { cout << "Member not found. Register the member first.\n"; return; }

        b->isIssued = true;
        b->issuedToId = memberId;
        members[memberId].borrowedIsbns.push_back(isbn);
        cout << "Book issued to member " << memberId << " successfully.\n";
    }

    void returnBook(const string& isbn) {
        Book* b = findByIsbn(isbn);
        if (!b) { cout << "Book not found.\n"; return; }
        if (!b->isIssued) { cout << "This book was not issued.\n"; return; }

        string memberId = b->issuedToId;
        b->isIssued = false;
        b->issuedToId = "";

        if (members.count(memberId)) {
            auto& list = members[memberId].borrowedIsbns;
            for (size_t i = 0; i < list.size(); i++) {
                if (list[i] == isbn) { list.erase(list.begin() + i); break; }
            }
        }
        cout << "Book returned successfully.\n";
    }

    // ---------------- File persistence ----------------

    void saveBooks() const {
        ofstream out(BOOKS_FILE);
        Node* cur = head;
        while (cur) {
            out << cur->book.isbn << "|" << cur->book.title << "|" << cur->book.author
                << "|" << cur->book.isIssued << "|" << cur->book.issuedToId << "\n";
            cur = cur->next;
        }
    }

    void loadBooks() {
        ifstream in(BOOKS_FILE);
        if (!in) return;
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string isbn, title, author, issuedStr, issuedTo;
            getline(ss, isbn, '|');
            getline(ss, title, '|');
            getline(ss, author, '|');
            getline(ss, issuedStr, '|');
            getline(ss, issuedTo, '|');
            Book b(isbn, title, author, issuedStr == "1", issuedTo);
            Node* n = new Node(b);
            n->next = head;
            head = n;
            isbnIndex[isbn] = n;
        }
    }

    void saveMembers() const {
        ofstream out(MEMBERS_FILE);
        for (const auto& p : members) {
            out << p.second.id << "|" << p.second.name;
            for (const auto& isbn : p.second.borrowedIsbns) out << "|" << isbn;
            out << "\n";
        }
    }

    void loadMembers() {
        ifstream in(MEMBERS_FILE);
        if (!in) return;
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string id, name, isbn;
            getline(ss, id, '|');
            getline(ss, name, '|');
            Member m(id, name);
            while (getline(ss, isbn, '|')) m.borrowedIsbns.push_back(isbn);
            members[id] = m;
        }
    }
};

// ---------------------------------------------------------
// Console menu
// ---------------------------------------------------------
void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===================================\n";
        cout << "   LIBRARY MANAGEMENT SYSTEM\n";
        cout << "===================================\n";
        cout << "1. Add Book\n";
        cout << "2. Remove Book\n";
        cout << "3. Display All Books\n";
        cout << "4. Search Book (title/author)\n";
        cout << "5. Register Member\n";
        cout << "6. Display All Members\n";
        cout << "7. Issue Book\n";
        cout << "8. Return Book\n";
        cout << "0. Exit (auto-saves to books.txt / members.txt)\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            string isbn, title, author;
            cout << "Enter ISBN: "; getline(cin, isbn);
            cout << "Enter Title: "; getline(cin, title);
            cout << "Enter Author: "; getline(cin, author);
            lib.addBook(Book(isbn, title, author));
        } else if (choice == 2) {
            string isbn;
            cout << "Enter ISBN to remove: "; getline(cin, isbn);
            lib.removeBook(isbn);
        } else if (choice == 3) {
            lib.displayAllBooks();
        } else if (choice == 4) {
            string kw;
            cout << "Enter title/author keyword: "; getline(cin, kw);
            lib.searchByTitleOrAuthor(kw);
        } else if (choice == 5) {
            string id, name;
            cout << "Enter Member ID: "; getline(cin, id);
            cout << "Enter Member Name: "; getline(cin, name);
            lib.addMember(id, name);
        } else if (choice == 6) {
            lib.displayAllMembers();
        } else if (choice == 7) {
            string isbn, id;
            cout << "Enter ISBN: "; getline(cin, isbn);
            cout << "Enter Member ID: "; getline(cin, id);
            lib.issueBook(isbn, id);
        } else if (choice == 8) {
            string isbn;
            cout << "Enter ISBN to return: "; getline(cin, isbn);
            lib.returnBook(isbn);
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    cout << "Data saved. Goodbye!\n";
    return 0;
}
