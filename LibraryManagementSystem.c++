#include <iostream>
#include <string>
using namespace std;

//====================== ABSTRACT BASE CLASS ======================

class LibraryItem
{
private:
    string title;
    string author;
    string dueDate;

public:

    LibraryItem()
    {
        title = "";
        author = "";
        dueDate = "";
    }

    LibraryItem(string t,string a,string d)
    {
        title=t;
        author=a;
        dueDate=d;
    }

    virtual ~LibraryItem(){}

    // Getters

    string getTitle()
    {
        return title;
    }

    string getAuthor()
    {
        return author;
    }

    string getDueDate()
    {
        return dueDate;
    }

    // Setters

    void setTitle(string t)
    {
        title=t;
    }

    void setAuthor(string a)
    {
        author=a;
    }

    void setDueDate(string d)
    {
        dueDate=d;
    }

    virtual void input()
    {
        cin.ignore();

        cout<<"Enter Title : ";
        getline(cin,title);

        cout<<"Enter Author : ";
        getline(cin,author);

        cout<<"Enter Due Date : ";
        getline(cin,dueDate);
    }

    // Pure Virtual Functions (Abstraction)

    virtual void checkOut()=0;

    virtual void returnItem()=0;

    virtual void displayDetails()=0;
};

//====================== BOOK ======================

class Book : public LibraryItem
{
private:

    string isbn;

public:

    void input()
    {
        LibraryItem::input();

        cout<<"Enter ISBN : ";
        getline(cin,isbn);

        try
        {
            if(isbn.length()!=13)
            {
                throw "Invalid ISBN!";
            }
        }
        catch(const char *msg)
        {
            cout<<msg<<endl;
        }
    }

    void checkOut()
    {
        cout<<"\nBook Checked Out Successfully.\n";
    }

    void returnItem()
    {
        cout<<"\nBook Returned Successfully.\n";
    }

    void displayDetails()
    {
        cout<<"\n----- BOOK -----"<<endl;
        cout<<"Title : "<<getTitle()<<endl;
        cout<<"Author : "<<getAuthor()<<endl;
        cout<<"Due Date : "<<getDueDate()<<endl;
        cout<<"ISBN : "<<isbn<<endl;
    }
};

//====================== DVD ======================

class DVD : public LibraryItem
{
private:

    int duration;

public:

    void input()
    {
        LibraryItem::input();

        cout<<"Enter Duration (Minutes): ";
        cin>>duration;

        try
        {
            if(duration<=0)
            {
                throw duration;
            }
        }
        catch(...)
        {
            cout<<"Invalid Duration!"<<endl;
        }
    }

    void checkOut()
    {
        cout<<"\nDVD Checked Out Successfully.\n";
    }

    void returnItem()
    {
        cout<<"\nDVD Returned Successfully.\n";
    }

    void displayDetails()
    {
        cout<<"\n----- DVD -----"<<endl;
        cout<<"Title : "<<getTitle()<<endl;
        cout<<"Author : "<<getAuthor()<<endl;
        cout<<"Due Date : "<<getDueDate()<<endl;
        cout<<"Duration : "<<duration<<" Minutes"<<endl;
    }
};

//====================== MAGAZINE ======================

class Magazine : public LibraryItem
{
private:

    int issueNumber;

public:

    void input()
    {
        LibraryItem::input();

        cout<<"Enter Issue Number : ";
        cin>>issueNumber;

        try
        {
            if(issueNumber<=0)
            {
                throw issueNumber;
            }
        }
        catch(...)
        {
            cout<<"Invalid Issue Number!"<<endl;
        }
    }

    void checkOut()
    {
        cout<<"\nMagazine Checked Out Successfully.\n";
    }

    void returnItem()
    {
        cout<<"\nMagazine Returned Successfully.\n";
    }

    void displayDetails()
    {
        cout<<"\n----- MAGAZINE -----"<<endl;
        cout<<"Title : "<<getTitle()<<endl;
        cout<<"Author : "<<getAuthor()<<endl;
        cout<<"Due Date : "<<getDueDate()<<endl;
        cout<<"Issue Number : "<<issueNumber<<endl;
    }
};
//====================== LIBRARY MANAGEMENT ======================

class LibraryManagement
{
private:
    LibraryItem *libraryItems[100];
    int totalItems;

public:

    LibraryManagement()
    {
        totalItems = 0;
    }

    void addItem()
    {
        int choice;

        cout << "\nSelect Item Type";
        cout << "\n1. Book";
        cout << "\n2. DVD";
        cout << "\n3. Magazine";
        cout << "\nEnter Choice : ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                libraryItems[totalItems] = new Book();
                break;

            case 2:
                libraryItems[totalItems] = new DVD();
                break;

            case 3:
                libraryItems[totalItems] = new Magazine();
                break;

            default:
                cout << "\nInvalid Choice!\n";
                return;
        }

        libraryItems[totalItems]->input();
        totalItems++;

        cout << "\nItem Added Successfully.\n";
    }

    void displayItems()
    {
        if(totalItems == 0)
        {
            cout << "\nNo Library Items Found.\n";
            return;
        }

        for(int i=0;i<totalItems;i++)
        {
            cout << "\n==============================";
            cout << "\nLibrary Item " << i+1;
            cout << "\n==============================";

            libraryItems[i]->displayDetails();
        }
    }

    void searchItem(string title)
    {
        bool found = false;

        for(int i=0;i<totalItems;i++)
        {
            if(libraryItems[i]->getTitle() == title)
            {
                cout << "\nItem Found\n";
                libraryItems[i]->displayDetails();
                found = true;
                break;
            }
        }

        if(!found)
        {
            cout << "\nItem Not Found.\n";
        }
    }

    void checkOutItem(string title)
    {
        bool found = false;

        for(int i=0;i<totalItems;i++)
        {
            if(libraryItems[i]->getTitle() == title)
            {
                libraryItems[i]->checkOut();   // Runtime Polymorphism
                found = true;
                break;
            }
        }

        if(!found)
        {
            cout << "\nItem Not Found.\n";
        }
    }

    void returnLibraryItem(string title)
    {
        bool found = false;

        for(int i=0;i<totalItems;i++)
        {
            if(libraryItems[i]->getTitle() == title)
            {
                libraryItems[i]->returnItem(); // Runtime Polymorphism
                found = true;
                break;
            }
        }

        if(!found)
        {
            cout << "\nItem Not Found.\n";
        }
    }

    ~LibraryManagement()
    {
        for(int i=0;i<totalItems;i++)
        {
            delete libraryItems[i];
        }
    }
};


//====================== MAIN FUNCTION ======================

int main()
{
    LibraryManagement library;

    int choice;
    string title;

    do
    {
        cout << "\n===================================";
        cout << "\n    LIBRARY MANAGEMENT SYSTEM";
        cout << "\n===================================";
        cout << "\n1. Add Library Item";
        cout << "\n2. Display All Items";
        cout << "\n3. Search Item";
        cout << "\n4. Check Out Item";
        cout << "\n5. Return Item";
        cout << "\n6. Exit";
        cout << "\nEnter Choice : ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                library.addItem();
                break;

            case 2:
                library.displayItems();
                break;

            case 3:
                cin.ignore();
                cout << "Enter Title : ";
                getline(cin,title);

                library.searchItem(title);
                break;

            case 4:
                cin.ignore();
                cout << "Enter Title : ";
                getline(cin,title);

                library.checkOutItem(title);
                break;

            case 5:
                cin.ignore();
                cout << "Enter Title : ";
                getline(cin,title);

                library.returnLibraryItem(title);
                break;

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 6);

    return 0;
}