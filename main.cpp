#include <iostream>
#include <string>
using namespace std;

class Book
{
public:
    string author;
    string title;
    int pages = 0;
    int year = 0;

    Book() = default;
    Book(string title, string author, int year, int pages)
    {
        this->title = title;
        this->author = author;
        this->year = year;
        this->pages = pages;
    }
};
class Library
{
public:
    string name;

private:
    Book arr[4];
    int collection = 0;

public:
    Library(string name)
    {
        this->name = name;
    }
    bool add_book(const Book &book)
    {
        if (collection >= 4)
        {
            cout << "Library is full" << endl;
            return false;
        }

        for (int i = 0; i < collection; i++)
        {
            if (arr[i].title == book.title)
            {
                cout << book.title <<" is already in the library" << endl;
                return false;
            }
        }

        arr[collection] = book;
        ++collection;
        cout << "Book " << book.title << " has been added" << endl;
        return true;
    }
    bool remove_book(const Book& book){

        int id = -1;
        for (int i = 0; i < collection; i++)
        {
            if (arr[i].title == book.title)
            {
                id = i;
                break;
            }
        }
        if (id == -1)
        {
            cout << "Book " << book.title << " was not found in the library" << endl;
            return false;
        }
        
        for (int j = id; j < collection - 1; j++)
        {
            arr[j] = arr[j + 1];
        }
        arr[collection - 1] = Book{};
        --collection;
        cout << "Book " << book.title << " was removed from the library" << endl;

        return true;
    
    }
    int amountp()
    {
        int total = 0;
        for (int i = 0; i < collection; i++)
        {
            total += arr[i].pages;
        }

        return total;
    }
    string oldest()
    {
        if (collection == 0)
        {
            return "";
        }
        int old = arr[0].year;
        string title = arr[0].title;
        for (int i = 0; i < collection; i++)
        {
            if (old > arr[i].year)
            {
                old = arr[i].year;
                title = arr[i].title;
            }
        }
        return title;
    }

    void print_books(){
        cout << "\n--- Available books in " << name << " (" << collection << "/4) ---" << endl;
        if (collection == 0){
            cout << "No books currently in the library." << endl;
        }
     for (int i = 0; i < collection; i++){
        cout << i + 1 << " | " << arr[i].title << " | - "
        << arr[i].author << " (" << arr[i].year << ", "
        << arr[i].pages << " pages )" << endl;
     }
    }
   
    ~Library()
    {
        cout << "Destructor Library" << this->name << endl;
        for (int i = 0; i < collection; i++)
        {
            cout << arr[i].title << " | " << arr[i].author << " | " << arr[i].year << " | " << arr[i].pages << " pages" << endl;
        }
    }
};

class Reader
{
    string name;
    string address;
    Library *library;
    Book arr2[3];
    int borrowed = 0;

public:
    Reader(string name, string address, Library &library)
    {
        this->name = name;
        this->address = address;
        this->library = &library;
    }
    bool take_book(const Book &book)
    {
        
        if (borrowed >= 3)
        {
            cout << "Reader " << name << " cannot borrow more than 3 books." << endl;
            return false;
        }

        for (int i = 0; i < borrowed; i++)
        {
            if (arr2[i].title == book.title)
            {
                cout << "Reader " << name << " already has " << book.title  << endl;                
                return false;
            }
        }
        if (library == nullptr || !library->remove_book(book)){
            cout << "Reader " << name << " could not borrow " << book.title << endl;
            return false;
        }
        arr2[borrowed] = book;
        borrowed++;
        cout << "Reader " << name << " borrowed " << book.title << "\" (" << borrowed << "/3)." << endl;
        return true;
    }

    bool return_book(const Book &book)
    {
        int id = -1;
        for (int i = 0; i < borrowed; i++)
        {
            if (arr2[i].title == book.title)
            {
                id = i;
                break;
            }
        }
        if (id == -1)
        {
            cout << "Reader " << name << " doesn't have " << book.title << endl;            
            return false;
        }
        if (library != nullptr && library->add_book(arr2[id])){
            cout << "Reader " << name << " returned " << book.title << endl;            
        }
            else{
                cout << "Reader " << name << " could not return " << book.title << " to library" << endl;
                return false;
            }
                
        for (int j = id; j < borrowed - 1; j++)
        {
            arr2[j] = arr2[j + 1];
        }
        arr2[borrowed - 1] = Book{};
        --borrowed;
        return true;
    }
    void print_borrowed(){

    cout << "\n--- Books borrowed by " << name << " (" << borrowed << "/3) ---" << endl;
    if(borrowed == 0){
        cout << "No borrowed books" << endl;
        return;
    }
    for (int i = 0; i < borrowed; i++){

        cout << arr2[i].title << " | " << arr2[i].author << " | " << arr2[i].year 
        << " | " << arr2[i].pages << " pages" << endl;

    }
        
    }

    ~Reader()
    {
        cout << "Destructor Reader" << this->name << ", " << this->address << " (Library: " << (library ? library->name : "none") << ")" << endl;
        for (int i = 0; i < borrowed; i++)
        {
            cout << arr2[i].title << " | " << arr2[i].author << " | " << arr2[i].year << " | " << arr2[i].pages << " pages" << endl;
        }
    }
};
int main()
{

    Library lib("Alfabet");
    Book b1("1984", "George Orwell", 1949, 328);
    Book b2("Animal Farm", "George Orwell", 1945, 112);
    Book b3("The Great Gatsby", "F. Scott Fitzgerald", 1925, 180);
    Book b4("Dune", "Frank Herbert", 1965, 688);

    lib.add_book(b1);
    lib.add_book(b2);
    lib.add_book(b3);
    lib.add_book(b4);
    lib.print_books();

    Reader reader("Alex", "Street", lib);
    reader.take_book(b1);
    reader.take_book(b2);
    reader.print_borrowed();
    lib.print_books();

    reader.return_book(b1);
    reader.print_borrowed();
    lib.print_books();

    cout << "Total pages: " << lib.amountp() << endl;
    cout << "Oldest book: " << lib.oldest() << endl;
    return 0;
}