#include <iostream>
#include <cstring>
using namespace std;
class Member;
class Book
{
private:
    char title[100];
    char author[100];
public:
    Book()
    {
        strcpy(title,"");
        strcpy(author,"");
    }
    Book(char *title, char *author)
    {
        strcpy(this->title,title);
        strcpy(this->author,author);
    }
    Book(const Book &b)
    {
        strcpy(this->title,b.title);
        strcpy(this->author,b.author);
    }
    void print()
    {
        cout<<title<<endl;
        cout<<author<<endl;
    }
    friend void showMembersWithManyBooks(Member members[], int n);
};
class Member
{
private:
    char name[100];
    Book borrowedBooks[50];
    int n;
public:
    Member()
    {
        strcpy(name,"");
        n=0;
    }
    Member(char *name, Book *borrowedBooks,int n)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->borrowedBooks[i]=borrowedBooks[i];
        }
    }
    Member(char *name)
    {
        strcpy(this->name,name);
        n=0;
    }
    void print()
    {
        cout<<"Member: "<<name<<endl;
        cout<<"Borrowed books: "<<endl;
        for (int i=0; i<n; i++)
        {
            borrowedBooks[i].print();

        }
    }
    void addBook(const Book &book)
    {
        borrowedBooks[n]=book;
        n++;
    }
    friend void showMembersWithManyBooks(Member members[], int n);
};
void showMembersWithManyBooks(Member members[], int n)
{
    int index=0;
    bool found=false;
    for (int i=0; i<n; i++)
    {
        if (members[i].n>=3)
        {
            found=true;
            members[i].print();
            if (members[i].n==3)
            {
                cout<<"Exactly 3 books"<<endl;
            }
            else
            {
                cout<<"More than 3 books"<<endl;
            }
        }
        if (members[i].n>members[index].n)
        {
            index=i;
        }
    }

    if (!found)
    {
        cout<<"No such member"<<endl;
    }

        cout<<"Member with most borrowed books: "<<members[index].name<<endl;
}
int main() {
    char testcase[100];
    cin.getline(testcase, 100);

    int n;
    cin >> n;
    cin.ignore();

    char ignore[100];
    cin.getline(ignore, 100);

    Member members[100];
    for (int i = 0; i < n; ++i) {
        char name[100];
        cin >> name;
        members[i] = Member(name);
    }

    int m;
    cin >> m;
    cin.ignore();

    cin.getline(ignore, 100);
    Book books[100];
    for (int i = 0; i < m; ++i) {
        char title[100], author[100];
        cin.getline(title, 100);
        cin.getline(author, 100);
        books[i] = Book(title, author);
    }

    int k;
    cin >> k;
    cin.ignore();

    cin.getline(ignore, 100);
    for (int i = 0; i < k; ++i) {
        int numMember, numBook;
        cin >> numMember >> numBook;
        numMember -= 1;
        numBook -= 1;
        members[numMember].addBook(books[numBook]);
    }

    if (strcmp(testcase, "TestBook") == 0) {
        for (int i = 0; i < m; ++i) {
            books[i].print();
        }
    } else if (strcmp(testcase, "TestMember") == 0) {
        for (int i = 0; i < n; ++i) {
            members[i].print();
        }
    } else {
        showMembersWithManyBooks(members, n);
    }

    return 0;
}