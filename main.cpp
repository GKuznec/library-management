#include <iostream>
#include <string>
#include <limits>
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
        if (title.empty())
        {
            throw invalid_argument("Book title cannot be empty");
        }
        if (pages <= 0)
        {
            throw invalid_argument("Pages must be greater than 0");
        }
        if (year <= 0)
        {
            throw invalid_argument("Year must be greater than 0");
        }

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
   
    const Book *find_book(const string &title) const
    {
        for (int i = 0; i < collection; i++)
        {
            if (arr[i].title == title)
            {
                return &arr[i];
            }
        }
        return nullptr;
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
    bool take_book(const string &title)
    {
        
        if (borrowed >= 3)
        {
            cout << "Reader " << name << " cannot borrow more than 3 books." << endl;
            return false;
        }

        for (int i = 0; i < borrowed; i++)
        {
            if (arr2[i].title == title)
            {
                cout << "Reader " << name << " already has " << title  << endl;                
                return false;
            }
        }
     const Book *found = library->find_book(title);
    if (found == nullptr)
    {
        cout << "Book " << title << " was not found in the library" << endl;
        return false;
    }
    Book copy = *found;             
    if (!library->remove_book(copy))
    {
        return false;
    }
    arr2[borrowed] = copy;
    borrowed++;
    cout << "Reader " << name << " borrowed " << title << " (" << borrowed << "/3)." << endl;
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

string read_line(const string &prompt)
{
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int read_number(const string &prompt)
{
    while (true)
    {
        cout << prompt;
        int x;
        if (cin >> x)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof())
        {
            return 0; 
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number" << endl;
    }
}
int main()
{
Library lib("Alfabet");
    Reader reader("Alex", "Street", lib);

    lib.add_book({"1984", "George Orwell", 1949, 328});
    lib.add_book({"Animal Farm", "George Orwell", 1945, 112});

    int choice = -1;
    while (choice != 0)
    {
        cout << "\n=== Library ===\n"
             << "1. Show library books\n"
             << "2. Add book to library\n"
             << "3. Reader takes book\n"
             << "4. Reader returns book\n"
             << "5. Show reader's books\n"
             << "6. Statistics\n"
             << "0. Exit\n";
        choice = read_number("> ");

        switch (choice)
        {
        case 1:
            lib.print_books();
            break;
        case 2:
        {
            string title = read_line("Title: ");
            string author = read_line("Author: ");
            int year = read_number("Year: ");
            int pages = read_number("Pages: ");
            lib.add_book(Book(title, author, year, pages));
            break;
        }
        case 3:
            reader.take_book(read_line("Title to take: "));
            break;
        case 4:
        {
            Book tmp;
            tmp.title = read_line("Title to return: ");
            reader.return_book(tmp); 
            break;
        }
        case 5:
            reader.print_borrowed();
            break;
        case 6:
            cout << "Total pages: " << lib.amountp() << endl;
            cout << "Oldest book: " << lib.oldest() << endl;
            break;
        case 0:
            cout << "Bye!" << endl;
            break;
        default:
            cout << "Unknown option." << endl;
        }
    }
    return 0;
}



