#include <iostream>
#include <string>
#include <fstream>
using namespace std;
const int MAX_BOOKS = 100;
class Book
{
public:
    int id;
    string title, author, genre;
    bool isIssued;

    Book()
    {
        id = -1;
        title = "";
        author = "";
        genre = "";
        isIssued = false;
    }
};

class LibraryManagementSystem
{
private:
    Book books[MAX_BOOKS];
    int issued[MAX_BOOKS];
    int totalBooks;

    void saveToFile()
    {
        ofstream file("library_data.txt", ios::out);
        if (file.is_open())
        {
            file << totalBooks << endl;
            for (int i = 0; i < totalBooks; i++)
            {
                file << books[i].id << endl;
                file << books[i].title << endl;
                file << books[i].author << endl;
                file << books[i].genre << endl;
                file << books[i].isIssued << endl;
                file << issued[i] << endl;
            }
            file.close();
            cout << "Library data saved to the file." << endl;
        }
        else
        {
            cerr << "Error: Unable to open file for writing." << endl;
        }
    }

    void loadFromFile()
    {
        ifstream file("library_data.txt");
        if (file.is_open())
        {
            file >> totalBooks;
            file.ignore();
            for (int i = 0; i < totalBooks; i++)
            {
                file >> books[i].id;
                file.ignore();
                getline(file, books[i].title);
                getline(file, books[i].author);
                getline(file, books[i].genre);
                file >> books[i].isIssued;
                file >> issued[i];
                file.ignore();
            }
            file.close();
            cout <<"Library data loaded from file." << endl;
        }
        else
        {
            cout << "No previous data found. Starting fresh." << endl;
        }
    }

public:
    LibraryManagementSystem():totalBooks(0)
    {
        for (int i=0; i<MAX_BOOKS; i++)
        {
            issued[i]=0;
        }
        loadFromFile();
    }

    ~LibraryManagementSystem()
    {
        saveToFile();
    }

    void addBook(int id, string title, string author, string genre)
    {
        if (totalBooks<MAX_BOOKS)
        {
            for (int i=0; i<totalBooks; i++)
            {
                if (books[i].id==id)
                {
                    cout<<"Book with this ID already exists!"<<endl;
                    return;
                }
            }
            books[totalBooks].id = id;
            books[totalBooks].title = title;
            books[totalBooks].author = author;
            books[totalBooks].genre = genre;
            books[totalBooks].isIssued = false;
            totalBooks++;
            cout<<"Book added successfully!"<<endl;
        }
        else
        {
            cout <<"Library is full. Cann'ot add more books."<<endl;
        }
    }

    void updateBook(int id, string title, string author, string genre)
    {
        for(int i=0; i<totalBooks; i++)
        {
            if(books[i].id == id)
            {
                books[i].title = title;
                books[i].author = author;
                books[i].genre = genre;
                cout<<"Book updated successfully!"<<endl;
                return;
            }
        }
        cout<<"Book with ID "<< id <<" not found."<<endl;
    }

    void deleteBook(int id)
    {
        for(int i=0; i<totalBooks; i++)
        {
            if(books[i].id==id)
            {
                for(int j=i; j<totalBooks-1; j++)
                {
                    books[j] = books[j + 1];
                    issued[j] = issued[j + 1];
                }
                totalBooks--;
                cout<<"Book deleted successfully!"<<endl;
                return;
            }
        }
        cout<<"Book with ID "<< id <<" not found."<<endl;
    }

    void issueBook(int id, int dueDays)
    {
        for(int i=0; i<totalBooks; i++)
        {
            if(books[i].id == id)
            {
                if(!books[i].isIssued)
                {
                    books[i].isIssued=true;
                    issued[i]=dueDays;
                    cout<<"Book issued successfully! Return within "<< dueDays <<" days."<<endl;
                }
                else
                {
                    cout << "Book is already issued." << endl;
                }
                return;
            }
        }
        cout<<"Book with ID " << id <<" not found." << endl;
    }

    void returnBook(int id, int daysLate)
    {
        for (int i=0; i<totalBooks; i++)
        {
            if (books[i].id==id)
            {
                if (books[i].isIssued)
                {
                    books[i].isIssued=false;
                    issued[i]=0;
                    if (daysLate>0)
                    {
                        int lateFee = daysLate*20;
                        cout << "Book returned late.So, Late fee: BDT" << lateFee << endl;
                    }
                    else
                    {
                        cout << "Book returned on time. No late fee." << endl;
                    }
                }
                else
                {
                    cout << "Book is not issued." << endl;
                }
                return;
            }
        }
        cout << "Book with ID " << id << " not found." << endl;
    }

    void searchBooks(string query, string type)
    {
        bool found = false;
        for (int i = 0; i < totalBooks; i++)
        {
            if ((type == "title" && books[i].title == query) ||
                    (type == "author" && books[i].author == query) ||
                    (type == "genre" && books[i].genre == query))
            {
                cout << "Book ID: " << books[i].id << endl
                     << "Title: " << books[i].title << endl
                     << "Author: " << books[i].author << endl
                     << "Genre: " << books[i].genre << endl
                     << (books[i].isIssued ? " [Issued]" : " [Available]") << endl;
                found = true;
            }
        }
        if (!found)
        {
            cout << "No books found with " << type << ": " << query << endl;
        }
    }

    void displayIssuedBooks()
    {
        cout << "Issued Books: " << endl;
        for (int i = 0; i < totalBooks; i++)
        {
            if (books[i].isIssued)
            {
                cout << "Book ID: " << books[i].id << ", Title: " << books[i].title << ", Due in: " << issued[i] << " days." << endl;
            }
        }
    }
};

void displayMenu()
{
    cout << "========================================"<<endl;
    cout << "Library Management System Menu:"<<endl;
    cout << "1. Add Book"<<endl;
    cout << "2. Update Book"<<endl;
    cout << "3. Delete Book"<<endl;
    cout << "4. Issue Book"<<endl;
    cout << "5. Return Book"<<endl;
    cout << "6. Search Books"<<endl;
    cout << "7. Display Issued Books"<<endl;
    cout << "8. Exit"<<endl;
    cout << "Please enter your choice: ";
}

int main()
{
    LibraryManagementSystem lms;
    int choice;

    do
    {
        displayMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int id;
            string title, author, genre;
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author: ";
            getline(cin, author);
            cout << "Enter Genre: ";
            getline(cin, genre);
            lms.addBook(id, title, author, genre);
            break;
        }
        case 2:
        {
            int id;
            string title, author, genre;
            cout << "Enter Book ID to Update: ";
            cin >> id;
            cin.ignore();
            cout << "Enter New Title: ";
            getline(cin, title);
            cout << "Enter New Author: ";
            getline(cin, author);
            cout << "Enter New Genre: ";
            getline(cin, genre);
            lms.updateBook(id, title, author, genre);
            break;
        }
        case 3:
        {
            int id;
            cout << "Enter Book ID to Delete: ";
            cin >> id;
            lms.deleteBook(id);
            break;
        }
        case 4:
        {
            int id, dueDays;
            cout << "Enter Book ID to Issue: ";
            cin >> id;
            cout << "Enter Number of Due Days: ";
            cin >> dueDays;
            lms.issueBook(id, dueDays);
            break;
        }
        case 5:
        {
            int id, daysLate;
            cout << "Enter Book ID to Return: ";
            cin >> id;
            cout << "Enter Days Late (0 if on time): ";
            cin >> daysLate;
            lms.returnBook(id, daysLate);
            break;
        }
        case 6:
        {
            string query, type;
            cout << "Search by (title/author/genre): ";
            cin >> type;
            cin.ignore();
            cout << "Enter Search Query: ";
            getline(cin, query);
            lms.searchBooks(query, type);
            break;
        }
        case 7:
            lms.displayIssuedBooks();
            break;
        case 8:
            cout << "Exits the code" << endl;
            break;
        default:
            cout << "Invalid choice. Please try again!!!!!" << endl;
        }
    }
    while (choice != 8);

    return 0;
}
