#include <iostream>
#include <iomanip>
#include<cstring>
using namespace std;
class Movie
{
protected:
    char *name;
    char zanr[40];
    double ocenkakorisnici;
    double ocenkakriticari;
    double pregledi;
public:
    Movie()
    {
        name=nullptr;
        strcpy(zanr,"");
        ocenkakorisnici=0;
        ocenkakriticari=0;
        pregledi=0;
    }
    Movie(char *name, char *zanr, double ocenkakorisnici, double ocenkakriticari, double pregledi)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        strcpy(this->zanr,zanr);
        this->ocenkakorisnici=ocenkakorisnici;
        this->ocenkakriticari=ocenkakriticari;
        this->pregledi=pregledi;
    }
    Movie(const Movie &m)
    {
        this->name=new char[strlen(m.name)+1];
        strcpy(this->name,m.name);
        strcpy(this->zanr,m.zanr);
        this->ocenkakorisnici=m.ocenkakorisnici;
        this->ocenkakriticari=m.ocenkakriticari;
        this->pregledi=m.pregledi;
    }
    Movie &operator=(const Movie &m)
    {
        if (this!=&m)
        {
            delete [] name;
            this->name=new char[strlen(m.name)+1];
            strcpy(this->name,m.name);
            strcpy(this->zanr,m.zanr);
            this->ocenkakorisnici=m.ocenkakorisnici;
            this->ocenkakriticari=m.ocenkakriticari;
            this->pregledi=m.pregledi;
        }
        return *this;
    }
    ~Movie()
    {
        delete [] name;
    }
    virtual double score()
    {
        return ocenkakorisnici*0.5+ocenkakriticari*0.4+pregledi*0.1;
    }
    virtual void print()
    {
        cout<<name<<" - "<<zanr<<endl;
        cout<<"User rating: "<<ocenkakorisnici<<" Critic rating: "<<ocenkakriticari<<" Views: "<<pregledi<<" Score: "<<fixed<<setprecision(2)<<score()<<endl;
    }
};
class PremiumMovie:public Movie
{
private:
    double ocenkafestivalska;
    int nagradi;
    int n;
public:
    PremiumMovie():Movie()
    {
        ocenkafestivalska=0;
        nagradi=0;
        n=0;
    }
    PremiumMovie(Movie &m, double ocenkafestivalska, int nagradi, int n):Movie(m)
    {
        this->ocenkafestivalska=ocenkafestivalska;
        this->n=n;
        this->nagradi=nagradi;
    }
    PremiumMovie(char *name, char *zanr, double ocenkakorisnici,
                double ocenkakriticari, double pregledi,
                double ocenkafestivalska, int nagradi, int n)
       : Movie(name, zanr, ocenkakorisnici, ocenkakriticari, pregledi)
    {
        this->ocenkafestivalska = ocenkafestivalska;
        this->nagradi = nagradi;
        this->n = n;
    }
    PremiumMovie(const PremiumMovie &p):Movie(p)
    {
        this->ocenkafestivalska=p.ocenkafestivalska;
        this->nagradi=p.nagradi;
        this->n=p.n;
    }
    PremiumMovie &operator=(const PremiumMovie &p)
    {
        if (this != &p)
        {
            Movie::operator=(p);

            this->ocenkafestivalska = p.ocenkafestivalska;
            this->nagradi = p.nagradi;
            this->n = p.n;
        }
        return *this;
    }
    ~PremiumMovie()
    {

    }
    double festivalScore()
    {
        return ocenkafestivalska*0.6+nagradi*0.2+n*0.2;
    }
    double score()
    {
            return (Movie::score()+festivalScore())/2;
    }
    void print()
    {
        Movie::print();
        cout << "Festival Score: " <<fixed<<setprecision(2)<< festivalScore() << endl;
        cout << "Final Score: " << fixed<<setprecision(2)<<score() << endl;
    }
};


int main() {

    int n;
    cin >> n;
    cin.ignore();

    for(int i = 0; i < n; i++) {

        int type;
        cin >> type;
        cin.ignore();

        if(type == 1) {
            // Movie
            char title[100], genre[40];
            double u, c, v;

            cin.getline(title,100);
            cin.getline(genre,40);
            cin >> u >> c >> v;
            cin.ignore();

            Movie m(title, genre, u, c, v);
            m.print();
        }
        else {
            // PremiumMovie
            char title[100], genre[40];
            double u, c, v, f;
            int a, ap;

            cin.getline(title,100);
            cin.getline(genre,40);
            cin >> u >> c >> v;
            cin >> f >> a >> ap;
            cin.ignore();

            PremiumMovie pm(title, genre, u, c, v, f, a, ap);
            pm.print();
        }
    }

    return 0;
}