#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
class Book
{
private:
    char naslov[50];
    char author[50];
    char ISBN[20];
    int n;
public:
    Book()
    {
        strcpy(naslov,"book-title");
        strcpy(author,"author");
        strcpy(ISBN,"978-00-00000-00-0");
        n=0;
    }
    Book(char *naslov, char *author, char *ISBN, int n)
    {
        strcpy(this->naslov,naslov);
        strcpy(this->author,author);
        strcpy(this->ISBN,ISBN);
        this->n=n;
    }
    bool checkIsbn()
    {
        if (ISBN[0]!='9' || ISBN[1]!='7' || ISBN[2]!='8' || ISBN[3]!='-')
        {
            return false;
        }
        int counter=0;
        int counter2=0;
        for (int i=0; i<strlen(ISBN); i++)
        {
            if (ISBN[i]=='-')
            {
                counter++;
            }
            if (isdigit(ISBN[i]))
            {
                counter2++;
            }
        }
        if (counter!=4 || counter2!=13)
        {
            return false;
        }
        return true;

    }
    friend ostream& operator<<(ostream &out, Book &b)
    {
        out<<b.naslov<<" - "<<b.author<<" : "<<b.ISBN<<endl;
        out<<"Publishers: "<<b.n<<endl;;
        return out;
    }
};
int main() {
    Book books[50];

    int N;

    //TODO read n books
    /*
     *
     * Your code here.
     *
     * */
    cin>>N;
    cin.ignore();
    for (int i=0; i<N; i++)
    {
        char naslov[50];
        char author[50];
        char ISBN[20];
        int n;
        cin.getline(naslov,50);
        cin.getline(author,50);
        cin.getline(ISBN,20);
        cin>>n;
        cin.ignore();
        books[i]=Book(naslov,author,ISBN,n);
    }
    int choice;
    cin >> choice;

    if (choice == 1) {
        for (int i = 0; i < N; ++i) {
            cout << books[i];
        }
    } else if (choice == 2) {
        for (int i = 0; i < N; ++i) {
            if (books[i].checkIsbn()) {
                cout << "VALID ISBN" << endl;
            } else {
                cout << "INVALID ISBN" << endl;
            }
        }
    } else {
        cout << "Test default constructor" << endl;
        cout << books[N+1];
    }

    return 0;
}
