#include <iostream>
#include <cstring>
using namespace std;
class Book
{
protected:
    char *name;
    char avtor[40];
    int n;
    double cena;
    double rejting;
public:
    Book()
    {
        name=nullptr;
        strcpy(avtor,"");
        n=0;
        cena=0;
        rejting=0;
    }
    Book(char *name, char *avtor, int n, double cena, double rejting)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        strcpy(this->avtor,avtor);
        this->n=n;
        this->cena=cena;
        this->rejting=rejting;
    }
    Book(const Book &b)
    {
        this->name=new char[strlen(b.name)+1];
        strcpy(this->name,b.name);
        strcpy(this->avtor,b.avtor);
        this->n=b.n;
        this->cena=b.cena;
        this->rejting=b.rejting;
    }
    Book &operator=(const Book &b)
    {
        if (this!=&b)
        {
            delete [] name;
            this->name=new char[strlen(b.name)+1];
            strcpy(this->name,b.name);
            strcpy(this->avtor,b.avtor);
            this->n=b.n;
            this->cena=b.cena;
            this->rejting=b.rejting;
        }
        return  *this;
    }
    ~Book()
    {
        delete [] name;
    }
    virtual  double value()
    {
        return cena+(rejting*10);
    }
    virtual void print()
    {
        cout<<name<<" - "<<avtor<<endl;
        cout<<"Pages: "<<n<<endl;
        cout<<"Price: "<<cena<<endl;
        cout<<"Rating: "<<rejting<<endl;
        cout<<"Value: "<<Book::value()<<endl;
    }
};
class EBook:public Book
{
private:
    double golemina;
    int download;
public:
    EBook()
    {
        golemina=0;
        download=0;
    }
    EBook(Book &b, double golemina, int download):Book(b)
    {
        this->golemina=golemina;
        this->download=download;
    }
    EBook(char *name, char *avtor, int n, double cena, double rejting,double golemina, int download):Book(name,avtor,n,cena,rejting)
    {
        this->golemina=golemina;
        this->download=download;
    }
    EBook(const EBook &e):Book(e)
    {
        this->golemina=e.golemina;
        this->download=e.download;
    }
    EBook &operator=(const EBook &e){
        if (this!=&e)
        {
            Book::operator=(e);
            this->golemina=e.golemina;
            this->download=e.download;
        }
        return *this;
    }
    ~EBook(){};
    double digitalValue()
    {
        return (rejting*15)+(download*0.01)-(golemina*0.2);
    }
    double value() override
    {
        return (Book::value()+digitalValue())/2.0;
    }
    void print()
    {
        Book::print();
        cout<<"Digital Value: "<<digitalValue()<<endl;
        cout<<"Total Value: "<<value()<<endl;
    }
};
int main() {

    char title[100];
    char author[40];
    int pages;
    double price, rating;
    double size;
    int downloads;

    Book *books = new Book[5];
    EBook *ebooks = new EBook[5];

    int n;
    cin >> n;

    if (n == 1) {

        cout << "BOOKS:" << endl;
        cout << "=========================" << endl;

        for (int i = 0; i < 5; i++) {
            cin >> title >> author >> pages >> price >> rating;
            books[i] = Book(title, author, pages, price, rating);
            books[i].print();
        }

    } else if (n == 2) {

        for (int i = 0; i < 5; i++) {
            cin >> title >> author >> pages >> price >> rating;
            cin >> size >> downloads;

            books[i] = Book(title, author, pages, price, rating);
            ebooks[i] = EBook(books[i], size, downloads);
        }

        cout << "BOOKS:" << endl;
        cout << "=========================" << endl;
        for (int i = 0; i < 5; i++)
            books[i].print();

        cout << "EBOOKS:" << endl;
        cout << "=========================" << endl;
        for (int i = 0; i < 5; i++)
            ebooks[i].print();

    } else if (n == 3) {

        for (int i = 0; i < 5; i++) {
            cin >> title >> author >> pages >> price >> rating;
            cin >> size >> downloads;

            ebooks[i] = EBook(title, author, pages, price, rating, size, downloads);
        }

        cout << "EBOOKS:" << endl;
        cout << "=========================" << endl;
        for (int i = 0; i < 5; i++)
            ebooks[i].print();
    }

    delete[] books;
    delete[] ebooks;
}