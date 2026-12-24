#include <iostream>
#include <cstring>
using namespace std;
class Book
{
private:
    char naslov[30];
    int ISBN;
    int godina;
public:
    Book()
    {
        strcpy(naslov,"");
        ISBN=0;
        godina=0;
    }
    Book(char *naslov, int ISBN, int godina)
    {
        strcpy(this->naslov,naslov);
        this->ISBN=ISBN;
        this->godina=godina;
    }
    Book(const Book &b)
    {
        strcpy(this->naslov,b.naslov);
        this->ISBN=b.ISBN;
        this->godina=b.godina;
    }
    ~Book()
    {
    };
    void print()
    {
        cout<<naslov<<" "<<ISBN<<" publish year: "<<godina<<endl;
    }
    char *getNaslov()
    {
        return naslov;
    }
    int getISBN()
    {
        return ISBN;
    }
    int getGodina()
    {
        return godina;
    }
};
class Reader
{
private:
    char ime[20];
    char prezime[20];
    Book favorite;
public:
    Reader()
    {
        strcpy(ime,"");
        strcpy(prezime,"");
    }
    Reader(char *ime, char *prezime, Book favorite)
    {
        strcpy(this->ime,ime);
        strcpy(this->prezime,prezime);
        this->favorite=favorite;
    }
    ~Reader(){};
    void print()
    {
        cout<<ime<<" "<<prezime<<" has a favourite book: "<<endl;
        favorite.print();
        cout<<endl;
    }
};
int main() {
    char title[30];
    int isbn;
    int year;
    char name[20];
    char surname[20];

    int testCase;

    cin >> testCase;

    cin >> title;
    cin >> isbn;
    cin >> year;
    cin >> name;
    cin >> surname;

    if (testCase == 1) {
        Book book(title, isbn, year);

        Reader reader(name, surname, book);
        reader.print();
    }
    if (testCase == 2) {
        Book book(Book(title, isbn, year));

        Reader reader(name, surname, book);
        reader.print();
    }

}
