#include <iostream>
#include <cstring>
using namespace std;
class Movie
{
protected:
    char *naslov;
    char zanr[30];
    double ocenka;
    int traenje;
public:
    Movie()
    {
        naslov=nullptr;
        strcpy(zanr,"");
        ocenka=0;
        traenje=0;
    }
    Movie(char *naslov, char *zanr, double ocenka, int traenje)
    {
        this->naslov=new char[strlen(naslov)+1];
        strcpy(this->naslov,naslov);
        strcpy(this->zanr,zanr);
        this->ocenka=ocenka;
        this->traenje=traenje;
    }
    Movie(const Movie &m)
    {
        this->naslov=new char[strlen(m.naslov)+1];
        strcpy(this->naslov,m.naslov);
        strcpy(this->zanr,m.zanr);
        this->ocenka=m.ocenka;
        this->traenje=m.traenje;
    }
    Movie &operator=(const Movie &m)
    {
        if (this!=&m)
        {
            delete [] naslov;
            this->naslov=new char[strlen(m.naslov)+1];
            strcpy(this->naslov,m.naslov);
            strcpy(this->zanr,m.zanr);
            this->ocenka=m.ocenka;
            this->traenje=m.traenje;
        }
        return *this;
    }
    ~Movie()
    {
        delete [] naslov;
    }
    virtual double score()
    {
        return 0.7*ocenka+0.3*(traenje/30.0);
    }
    void print()
    {
        cout<<naslov<<" ("<<zanr<<")"<<endl;
        cout<<"Rating: "<<ocenka<<endl;
        cout<<"Duration: "<<traenje<<" min"<<endl;
        cout<<"Score: "<<Movie::score()<<endl;
    }
};
class AwardMovie:public Movie
{
private:
    char name[50];
    int godina;
    int n;
public:
    AwardMovie()
    {
        strcpy(name,"");
        godina=0;
        n=0;
    }
    AwardMovie(Movie &m,char *name, int godina, int n):Movie(m)
    {
        strcpy(this->name,name);
        this->godina=godina;
        this->n=n;
    }
    AwardMovie(char *naslov, char *zanr, double ocenka, int traenje,char *name, int godina, int n):Movie(naslov,zanr,ocenka,traenje)
    {
        strcpy(this->name,name);
        this->godina=godina;
        this->n=n;
    }
    AwardMovie(const AwardMovie &a)
    {
        strcpy(this->name,a.name);
        this->godina=a.godina;
        this->n=a.n;
    }
    AwardMovie &operator=(const AwardMovie &a)
    {
        if (this!=&a)
        {
            Movie::operator=(a);

            strcpy(this->name,a.name);
            this->godina=a.godina;
            this->n=a.n;
        }
        return *this;
    }
    ~AwardMovie(){};
    double awardScore()
    {
        return 0.5*(godina-1900)/100.0+(0.5*n);
    }
    double score()
    {
        return (Movie::score()+awardScore())/2.0;
    }
    void print()
    {
        Movie::print();
        cout<<"Award: "<<name<<" ("<<godina<<")"<<endl;
        cout<<"Nominations: "<<n<<endl;
        cout<<"Award Score: "<<awardScore()<<endl;
        cout<<"New Score: "<<score()<<endl;
    }
};
int main() {
    char title[100], genre[30], award[50];
    double rating;
    int duration, awardYear, nominations;
    int n;
    cin >> n;

    Movie * movies = new Movie[5];
    AwardMovie * aMovies = new AwardMovie[5];

    if (n == 1) {
        cout << "MOVIES:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i) {
            cin >> title >> genre >> rating >> duration;
            movies[i] = Movie(title, genre, rating, duration);
            movies[i].print();
        }
    }
    else if (n == 2) {
        for (int i = 0; i < 5; ++i) {
            cin >> title >> genre >> rating >> duration;
            cin >> award >> awardYear >> nominations;
            movies[i] = Movie(title, genre, rating, duration);
            aMovies[i] = AwardMovie(movies[i], award, awardYear, nominations);
        }
        cout << "MOVIES:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i)
            movies[i].print();
        cout << "AWARD MOVIES:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i)
            aMovies[i].print();
    }
    else if (n == 3) {
        for (int i = 0; i < 5; ++i) {
            cin >> title >> genre >> rating >> duration;
            cin >> award >> awardYear >> nominations;
            aMovies[i] = AwardMovie(title, genre, rating, duration,
                                    award, awardYear, nominations);
        }
        cout << "AWARD MOVIES:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i)
            aMovies[i].print();
    }

    delete [] movies;
    delete [] aMovies;
    return 0;
}