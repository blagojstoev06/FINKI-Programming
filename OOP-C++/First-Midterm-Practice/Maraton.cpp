#include <iostream>
#include <cstring>
using namespace std;
class Ucesnik
{
private:
    char *name;
    bool pol;
    int vozrast;
public:
    Ucesnik()
    {
        name=nullptr;
        pol=false;
        vozrast=0;
    }
    Ucesnik(char *name, bool pol, int vozrast)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        this->pol=pol;
        this->vozrast=vozrast;
    }
    Ucesnik(const Ucesnik &u)
    {
        this->name=new char[strlen(u.name)+1];
        strcpy(this->name,u.name);
        this->pol=u.pol;
        this->vozrast=u.vozrast;
    }
    Ucesnik &operator=(const Ucesnik &u)
    {
        if (this!=&u)
        {
            delete [] name;
            this->vozrast=u.vozrast;
            this->pol=u.pol;
            this->name=new char[strlen(u.name)+1];
            strcpy(this->name,u.name);
        }
        return *this;
    }
    ~Ucesnik()
    {
        delete [] name;
    }

     bool operator>(const Ucesnik &u)
    {
            return vozrast>u.vozrast;
    }
    friend ostream&  operator<<(ostream &out, Ucesnik &u)
    {
        out<<u.name<<endl;
        if (u.pol)
        {
               out<<"mashki"<<endl;
        }
        else
        {
            out<<"zhenski"<<endl;
        }

        out<<u.vozrast<<endl;
        return out;
    }
    int getVozrast()
    {
        return vozrast;
    }
};
class Maraton
{
private:
    char lokacija[100];
    Ucesnik *ucesnik;
    int n;
public:
    Maraton()
    {
        strcpy(lokacija,"");
        ucesnik=nullptr;
        n=0;
    }
    Maraton(char *lokacija, Ucesnik *ucesnik, int n)
    {
        strcpy(this->lokacija,lokacija);
        this->n=n;
        this->ucesnik=new Ucesnik[n];
        for (int i=0; i<n; i++)
        {
            this->ucesnik[i]=ucesnik[i];
        }
    }
    Maraton(const Maraton &m)
    {
        strcpy(this->lokacija,m.lokacija);
        this->n=m.n;
        this->ucesnik=new Ucesnik[m.n];
        for (int i=0; i<m.n; i++)
        {
            this->ucesnik[i]=m.ucesnik[i];
        }
    }
    Maraton(char *lokacija)
    {
        strcpy(this->lokacija,lokacija);
        n=0;
        ucesnik=nullptr;
    }
    ~Maraton()
    {
        delete [] ucesnik;
    }
    Maraton &operator+=(const Ucesnik &u)
    {
        Ucesnik *tmp= new Ucesnik[n+1];
        for (int i=0; i<n; i++)
        {
            tmp[i]=ucesnik[i];
        }
        tmp[n]=u;
        delete [] ucesnik;
        ucesnik=tmp;
        n++;
        return *this;
    }
    double prosecnoVozrast()
    {
        double prosecno=0;
        for (int i=0; i<n; i++)
        {
            prosecno+=ucesnik[i].getVozrast();
        }
        return prosecno/n;
    }
    void pecatiPomladi(Ucesnik &u)
    {
        for (int i=0; i<n; i++)
        {
            if (ucesnik[i].getVozrast()<u.getVozrast())
            {
                cout<<ucesnik[i];
            }
        }
    }
};
int main() {
    char ime[100];
    bool maski;
    int vozrast, n;
    cin >> n;
    char lokacija[100];
    cin >> lokacija;
    Maraton m(lokacija);
    Ucesnik **u = new Ucesnik*[n];
    for(int i = 0; i < n; ++i) {
        cin >> ime >> maski >> vozrast;
        u[i] = new Ucesnik(ime, maski, vozrast);
        m += *u[i];
    }
    m.pecatiPomladi(*u[n - 1]);
    cout << m.prosecnoVozrast() << endl;
    for(int i = 0; i < n; ++i) {
        delete u[i];
    }
    delete [] u;
    return 0;
}
