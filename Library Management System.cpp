#include <iostream>
#include <unordered_map>
#include <queue>
#include <set>
#include <string>
#include<windows.h>
#include <cctype>  // For tolower

using namespace std;

// Trie structure for prefix-based search
struct TrieNode {
    TrieNode* children[26];
    bool isEndOfWord;
    TrieNode() {
        isEndOfWord = false;
        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
    }
};

class Trie {
private:
    TrieNode* root;
public:
    Trie() {
        root = new TrieNode();
    }

    void insert(string word) {
        TrieNode* node = root;
        for (char c : word) {
            int index = tolower(c) - 'a';  // Convert character to lowercase and then get index
            if (index < 0 || index >= 26) {
                cout << "\t\t\t\t\t\t\t   Invalid character in book title: " << c << endl;
                return;  // Skip invalid character titles
            }
            if (!node->children[index])
                node->children[index] = new TrieNode();
            node = node->children[index];
        }
        node->isEndOfWord = true;
    }

    // For prefix-based search
    bool startsWith(string prefix) {
        TrieNode* node = root;
        for (char c : prefix) {
            int index = tolower(c) - 'a';  // Convert character to lowercase and then get index
            if (index < 0 || index >= 26) {
                return false;
            }
            if (!node->children[index])
                return false;
            node = node->children[index];
        }
        return true;
    }
};

// Graph structure for related books and authors
class Graph {
private:
    unordered_map<string, set<string>> adjList;
public:
    void addEdge(string book, string relatedBook) {
        adjList[book].insert(relatedBook);
        adjList[relatedBook].insert(book);  // undirected relationship
    }

    void removeEdge(string book, string relatedBook) {
        adjList[book].erase(relatedBook);
        adjList[relatedBook].erase(book);
    }

    void printRelatedBooks(string book) {
        cout << "\t\t\t\t\t\t\t   Books related to " << book << ":\n";
        for (auto& related : adjList[book]) {
            cout << "\t\t\t\t\t\t\t   -" << related << endl;
        }
    }
};

class node {
public:
    int id; // Unique ID for each book
    string name;
    string author;
    string subject;
    int quantity;
    int shelf;
    int cabinet;
    node* next;
    node* prev;

    node() {
        next = nullptr;
        prev = nullptr;
    }
};

class doublylist {
private:
    node* head;
    node* current;
    node* tail;
    Trie trie;
    Graph graph;
    queue<int> borrowQueue; // Borrow queue now uses book IDs
    static int idCounter; // Static counter to assign unique IDs

public:
    doublylist() {
        head = nullptr;
        current = nullptr;
        tail = nullptr;
    }

    // Add a book to the library and update Trie and Graph
    void addlist(string q, string e, string r, int w, int y, int o) {
        node* temp = new node;
        temp->id = ++idCounter; // Assign a unique ID
        temp->name = q;
        temp->author = e;
        temp->subject = r;
        temp->quantity = w;
        temp->shelf = y;
        temp->cabinet = o;
        trie.insert(q); // Add book name to Trie

        if (head == nullptr) {
            head = temp;
            current = temp;
            tail = temp;
        }
        else {
            temp->prev = current;
            current->next = temp;
            current = current->next;
            tail = temp;
        }

        // Relating books based on the same author or subject
        node* p = head;
        while (p != nullptr) {
            if (p != temp && (p->author == temp->author || p->subject == temp->subject)) {
                graph.addEdge(p->name, temp->name);
            }
            p = p->next;
        }
    }

    void Printlist() {
        node* pl = head;
        cout << "\t\t\t\t\t\t\t   =============MY LIBRARY LIST==============:" << endl;
        while (pl != nullptr) {
            cout << "\t\t\t\t\t\t\t   ID of Book is = " << pl->id << endl;
            cout << "\t\t\t\t\t\t\t   Name of Book is = " << pl->name << endl;
            cout << "\t\t\t\t\t\t\t   Author Of Book is = " << pl->author << endl;
            cout << "\t\t\t\t\t\t\t   The Subject Of Books is = " << pl->subject << endl;
            cout << "\t\t\t\t\t\t\t   Quantity of Book is = " << pl->quantity << endl;
            cout << "\t\t\t\t\t\t\t   The Shelf No is = " << pl->shelf << endl;
            cout << "\t\t\t\t\t\t\t   The Cabinet No is = " << pl->cabinet << endl;
            cout << "\t\t\t\t\t\t\t   -------------------------------------------------" << endl;
            pl = pl->next;
        }
    }

    void searchById(int id) {
        node* currentptr = head;
        while (currentptr != nullptr) {
            if (currentptr->id == id) {
                cout << "\t\t\t\t\t\t\t   Book found:\n";
                cout << "\t\t\t\t\t\t\t   ID of Book is = " << currentptr->id << endl;
                cout << "\t\t\t\t\t\t\t   Name of Book is = " << currentptr->name << endl;
                cout << "\t\t\t\t\t\t\t   Author Of Book is = " << currentptr->author << endl;
                cout << "\t\t\t\t\t\t\t   The Subject Of Book is = " << currentptr->subject << endl;
                cout << "\t\t\t\t\t\t\t   Quantity of Book is = " << currentptr->quantity << endl;
                cout << "\t\t\t\t\t\t\t   The Shelf No is = " << currentptr->shelf << endl;
                cout << "\t\t\t\t\t\t\t   The Cabinet No is = " << currentptr->cabinet << endl;
                return;
            }
            currentptr = currentptr->next;
        }
        cout << "\t\t\t\t\t\t\t   No book found with ID: " << id << endl;
    }

    void BorrowBookById(int id) {
        node* currentptr = head;
        while (currentptr != nullptr) {
            if (currentptr->id == id) {
                // Check if the book has any copies available
                if (currentptr->quantity > 0) {
                    borrowQueue.push(id); // Add to borrowing queue using ID
                    currentptr->quantity--;  // Decrease quantity
                    cout << "\t\t\t\t\t\t\t   Book borrowed: " << currentptr->name << " (ID: " << id << ")" << endl;
                    cout << "\t\t\t\t\t\t\t   Remaining quantity: " << currentptr->quantity << endl;
                }
                else {
                    cout << "\t\t\t\t\t\t\t   Sorry, no copies of " << currentptr->name << " are available to borrow." << endl;
                }
                return;
            }
            currentptr = currentptr->next;
        }
        cout << "\t\t\t\t\t\t\t   Book not found with ID: " << id << endl;
    }

    void ReturnBookById(int id) {
        if (!borrowQueue.empty() && borrowQueue.front() == id) {
            borrowQueue.pop();
            node* currentptr = head;
            while (currentptr != nullptr) {
                if (currentptr->id == id) {
                    currentptr->quantity++;  // Increment quantity when the book is returned
                    cout << "\t\t\t\t\t\t\t   Book with ID: " << id << " returned." << endl;
                    cout << "\t\t\t\t\t\t\t   Updated quantity: " << currentptr->quantity << endl;
                    return;
                }
                currentptr = currentptr->next;
            }
        }
        else {
            cout << "\t\t\t\t\t\t\t   No such book to return or not borrowed first with ID: " << id << endl;
        }
    }


    // Print related books using the graph
    void printRelatedBooks(string book) {
        graph.printRelatedBooks(book);
    }

    // Check the borrowing queue
    void checkBorrowQueue() {
        if (borrowQueue.empty()) {
            cout << "\t\t\t\t\t\t\t   No books are currently borrowed." << endl;
        }
        else {
            cout << "\t\t\t\t\t\t\t   Currently borrowed books by ID in order: ";
            queue<int> tempQueue = borrowQueue;
            while (!tempQueue.empty()) {
                cout << tempQueue.front() << " ";
                tempQueue.pop();
            }
            cout << endl;
        }
    }

    // Remove a book by ID
    void removeBookById(int id) {
        node* currentptr = head;
        while (currentptr != nullptr) {
            if (currentptr->id == id) {
                // Remove the node from the linked list
                if (currentptr->prev) {
                    currentptr->prev->next = currentptr->next;
                }
                else {
                    head = currentptr->next; // Update head if necessary
                }
                if (currentptr->next) {
                    currentptr->next->prev = currentptr->prev;
                }
                else {
                    tail = currentptr->prev; // Update tail if necessary
                }
                // Remove edges from graph
                node* p = head;
                while (p != nullptr) {
                    graph.removeEdge(p->name, currentptr->name);
                    p = p->next;
                }

                delete currentptr; // Free memory
                cout << "\t\t\t\t\t\t\t   Book with ID " << id << " has been removed." << endl;
                return;
            }
            currentptr = currentptr->next;
        }
        cout << "\t\t\t\t\t\t\t   No book found with ID: " << id << endl;
    }
};

// Static variable initialization
int doublylist::idCounter = 0;

void loadingBar() {
    system("color 09");
    char a = 177, b = 219;
    cout << "\n\n\n\n";
    cout << "\t\t\t\t\t   [Welcome to Air University Multan Campus LIBRARY]" << endl;
    cout << "\n\n\n\n\t\t\t\t\t   Loading...\n\n";
    cout << "\t\t\t\t\t";
    for (int i = 0; i < 26; i++)
        printf("%c", a);
    cout << "\r";
    cout << "\t\t\t\t\t";
    for (int i = 0; i < 26; i++) {
        printf("%c", b);
        fflush(stdout);
        Sleep(100);
    }
    cout << "\n\n";
}
void header() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    cout << endl;
    cout << endl;
    SetConsoleTextAttribute(hConsole, 6);
	cout << "\t\t\t\t\t\t\t   ***************************************************" << endl;
    cout << "\t\t\t\t\t\t\t   ***************************************************" << endl;
    cout << "\t\t\t\t\t\t\t   **********  LIBRARY  MANAGEMENT  SYSTEM  **********" << endl;
    cout << "\t\t\t\t\t\t\t   ***************************************************" << endl;
    cout << "\t\t\t\t\t\t\t   ***************************************************" << endl;
    SetConsoleTextAttribute(hConsole, 15);
}
int main() {
    system("cls");
    loadingBar();
    system("cls");
    header();
    doublylist r1;
    r1.addlist("To Kill a Mockingbird", "Harper Lee", "Fiction", 5, 1, 1);
    r1.addlist("1984", "George Orwell", "Dystopian", 8, 1, 2);
    r1.addlist("Pride and Prejudice", "Jane Austen", "Romance", 6, 2, 1);
    r1.addlist("The Great Gatsby", "F. Scott Fitzgerald", "Fiction", 4, 2, 2);
    r1.addlist("Moby Dick", "Herman Melville", "Adventure", 3, 3, 1);
    r1.addlist("War and Peace", "Leo Tolstoy", "Historical Fiction", 2, 3, 2);
    r1.addlist("The Catcher in the Rye", "J.D. Salinger", "Fiction", 7, 4, 1);
    r1.addlist("Brave New World", "Aldous Huxley", "Dystopian", 5, 4, 2);
    r1.addlist("The Alchemist", "Paulo Coelho", "Adventure", 4, 5, 1);
    r1.addlist("The Lord of the Rings", "J.R.R. Tolkien", "Fantasy", 10, 5, 2);
    r1.addlist("The Grapes of Wrath", "John Steinbeck", "Fiction", 3, 6, 1);
    r1.addlist("Fahrenheit 451", "Ray Bradbury", "Dystopian", 5, 6, 2);
    r1.addlist("The Picture of Dorian Gray", "Oscar Wilde", "Fiction", 4, 7, 1);
    r1.addlist("Jane Eyre", "Charlotte Brontë", "Romance", 5, 7, 2);
    r1.addlist("The Hobbit", "J.R.R. Tolkien", "Fantasy", 8, 8, 1);
    r1.addlist("Animal Farm", "George Orwell", "Satire", 6, 8, 2);
    r1.addlist("The Chronicles of Narnia", "C.S. Lewis", "Fantasy", 5, 9, 1);
    r1.addlist("Wuthering Heights", "Emily Brontë", "Gothic Fiction", 4, 9, 2);
    r1.addlist("The Fault in Our Stars", "John Green", "Young Adult", 7, 10, 1);
    r1.addlist("Little Women", "Louisa May Alcott", "Fiction", 3, 10, 2);

    while (true) {
        system("cls"); // Clear screen at the start of each menu loop
        int num;
        header();
        cout << "\t\t\t\t\t\t\t   1) To Show All the Books:" << endl;
        cout << "\t\t\t\t\t\t\t   2) To Borrow a Book by ID:" << endl;
        cout << "\t\t\t\t\t\t\t   3) To Return a Book by ID:" << endl;
        cout << "\t\t\t\t\t\t\t   4) To Search Books by ID:" << endl;
        cout << "\t\t\t\t\t\t\t   5) To See Related Books:" << endl;
        cout << "\t\t\t\t\t\t\t   6) To Check Borrow Queue:" << endl;
        cout << "\t\t\t\t\t\t\t   7) To Add a New Book:" << endl;
        cout << "\t\t\t\t\t\t\t   8) To Remove a Book by ID:" << endl;
        cout << "\t\t\t\t\t\t\t   9) To Exit the Program:" << endl;
        cout << "\t\t\t\t\t\t\t   Enter your choice: ";
        cin >> num;

        if (num == 1) {
            r1.Printlist();
        }
        else if (num == 2) {
            int bookId;
            cout << "\t\t\t\t\t\t\t   Enter the ID of the book to borrow: ";
            cin >> bookId;
            r1.BorrowBookById(bookId);
        }
        else if (num == 3) {
            int bookId;
            cout << "\t\t\t\t\t\t\t   Enter the ID of the book to return: ";
            cin >> bookId;
            r1.ReturnBookById(bookId);
        }
        else if (num == 4) {
            int bookId;
            cout << "\t\t\t\t\t\t\t   Enter the ID of the book to search: ";
            cin >> bookId;
            r1.searchById(bookId); // Call the new search function
        }
        else if (num == 5) {
            string bookName;
            cout << "\t\t\t\t\t\t\t   Enter the name of the book to see related books: ";
            cin.ignore(); // Clear the input buffer
            getline(cin, bookName);
            r1.printRelatedBooks(bookName);
        }
        else if (num == 6) {
            r1.checkBorrowQueue();
        }
        else if (num == 7) {
            string name, author, subject;
            int quantity, shelf, cabinet;

            cout << "\t\t\t\t\t\t\t   Enter the book name: ";
            cin.ignore(); // Clear input buffer
            getline(cin, name);
            cout << "\t\t\t\t\t\t\t   Enter the author: ";
            getline(cin, author);
            cout << "\t\t\t\t\t\t\t   Enter the subject: ";
            getline(cin, subject);
            cout << "\t\t\t\t\t\t\t   Enter the quantity: ";
            cin >> quantity;
            cout << "\t\t\t\t\t\t\t   Enter the shelf number: ";
            cin >> shelf;
            cout << "\t\t\t\t\t\t\t   Enter the cabinet number: ";
            cin >> cabinet;

            r1.addlist(name, author, subject, quantity, shelf, cabinet);
            cout << "\t\t\t\t\t\t\t   New book added successfully!" << endl;
        }
        else if (num == 8) {
            int bookId;
            cout << "\t\t\t\t\t\t\t   Enter the ID of the book to remove: ";
            cin >> bookId;
            r1.removeBookById(bookId);
        }
        else if (num == 9) {
        	cout<<endl;
            cout << "Exiting the program. Goodbye!";
            break;
        }
        else {
            cout << "\t\t\t\t\t\t\t   Invalid option. Please try again." << endl;
        }
        cout << "\t\t\t\t\t\t\t   ";
        system("pause"); // Pause before returning to the menu
    }

    return 0;
}
