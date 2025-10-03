#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

class Node;
class LibraryManager;

class Book {
private:
    int bookNumber;
    std::string title;
    std::string author;
    std::string publisher;
    int copies;

public:
    Book(int num = 0, std::string t = "", std::string a = "", std::string p = "", int c = 0)
        : bookNumber(num), title(t), author(a), publisher(p), copies(c) {}

    int getBookNumber() const { return bookNumber; }
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getPublisher() const { return publisher; }
    int getCopies() const { return copies; }

    void setBookNumber(int num) { bookNumber = num; }
    void setTitle(std::string t) { title = t; }
    void setAuthor(std::string a) { author = a; }
    void setPublisher(std::string p) { publisher = p; }
    void setCopies(int c) { copies = c; }
};

class Node {
public:
    Book book;
    Node* next;

    Node(Book b) : book(b), next(nullptr) {}
};

class LibraryManager {
private:
    Node* head;

public:
    LibraryManager() : head(nullptr) {}

    bool addBook(const Book& book) {
        if (searchBook(book.getBookNumber()) != nullptr) {
            std::cout << "❌ Book Number already exists!\n";
            return false;
        }

        Node* newNode = new Node(book);
        if (!head) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        std::cout << "✅ Book added successfully!\n";
        return true;
    }

    void viewBooks() const {
        if (!head) {
            std::cout << "📚 No books in the library.\n";
            return;
        }

        std::cout << "\n" << std::left << std::setw(5) << "ID"
                  << std::setw(25) << "Title"
                  << std::setw(20) << "Author"
                  << std::setw(20) << "Publisher"
                  << std::setw(10) << "Copies" << std::endl;
        std::cout << std::string(80, '-') << std::endl;

        Node* temp = head;
        while (temp) {
            std::cout << std::left << std::setw(5) << temp->book.getBookNumber()
                      << std::setw(25) << temp->book.getTitle()
                      << std::setw(20) << temp->book.getAuthor()
                      << std::setw(20) << temp->book.getPublisher()
                      << std::setw(10) << temp->book.getCopies() << std::endl;
            temp = temp->next;
        }
        std::cout << std::endl;
    }

    Node* searchBook(int bookNum) const {
        Node* temp = head;
        while (temp) {
            if (temp->book.getBookNumber() == bookNum) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }

    bool updateBook(int bookNum) {
        Node* node = searchBook(bookNum);
        if (!node) {
            std::cout << "❌ Book not found!\n";
            return false;
        }

        std::cout << "Enter new Title: ";
        std::string title; std::getline(std::cin >> std::ws, title);
        node->book.setTitle(title);

        std::cout << "Enter new Author: ";
        std::string author; std::getline(std::cin >> std::ws, author);
        node->book.setAuthor(author);

        std::cout << "Enter new Publisher: ";
        std::string publisher; std::getline(std::cin >> std::ws, publisher);
        node->book.setPublisher(publisher);

        std::cout << "Enter new Copies: ";
        int copies; std::cin >> copies;
        node->book.setCopies(copies);

        std::cout << "✅ Book updated successfully!\n";
        return true;
    }

    bool deleteBook(int bookNum) {
        if (!head) {
            std::cout << "❌ Library is empty!\n";
            return false;
        }

        if (head->book.getBookNumber() == bookNum) {
            Node* temp = head;
            head = head->next;
            delete temp;
            std::cout << "✅ Book deleted successfully!\n";
            return true;
        }

        Node* current = head;
        while (current->next) {
            if (current->next->book.getBookNumber() == bookNum) {
                Node* temp = current->next;
                current->next = current->next->next;
                delete temp;
                std::cout << "✅ Book deleted successfully!\n";
                return true;
            }
            current = current->next;
        }

        std::cout << "❌ Book not found!\n";
        return false;
    }

    ~LibraryManager() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
};

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

Book getBookInput() {
    int num, copies;
    std::string title, author, publisher;

    std::cout << "Enter Book Number: ";
    std::cin >> num;
    clearInputBuffer();

    std::cout << "Enter Title: ";
    std::getline(std::cin, title);

    std::cout << "Enter Author: ";
    std::getline(std::cin, author);

    std::cout << "Enter Publisher: ";
    std::getline(std::cin, publisher);

    std::cout << "Enter Number of Copies: ";
    std::cin >> copies;

    return Book(num, title, author, publisher, copies);
}

int main() {
    LibraryManager library;
    int choice;

    std::cout << "🏛️  Welcome to Library Management System!\n\n";

    do {
        std::cout << "1. Add Book\n";
        std::cout << "2. View All Books\n";
        std::cout << "3. Search Book\n";
        std::cout << "4. Update Book\n";
        std::cout << "5. Delete Book\n";
        std::cout << "6. Exit\n";
        std::cout << "Enter your choice: ";
        std::cin >> choice;
        clearInputBuffer();

        switch (choice) {
            case 1:
                library.addBook(getBookInput());
                break;
            case 2:
                library.viewBooks();
                break;
            case 3: {
                int num;
                std::cout << "Enter Book Number to search: ";
                std::cin >> num;
                Node* found = library.searchBook(num);
                if (found) {
                    std::cout << "✅ Found: " << found->book.getTitle() << " by " << found->book.getAuthor() << std::endl;
                } else {
                    std::cout << "❌ Book not found!\n";
                }
                break;
            }
            case 4: {
                int num;
                std::cout << "Enter Book Number to update: ";
                std::cin >> num;
                library.updateBook(num);
                break;
            }
            case 5: {
                int num;
                std::cout << "Enter Book Number to delete~: ";
                std::cin >> num;
                library.deleteBook(num);
                break;
            }
            case 6:
                std::cout << "👋 Goodbye!\n";
                break;
            default:
                std::cout << "❌ Invalid choice! Try again.\n";
        }
        std::cout << std::endl;
    } while (choice != 6);

    return 0;
}