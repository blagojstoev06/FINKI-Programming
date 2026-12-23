#include <iostream>
#include <cstring>
using namespace std;
class Patnik
{
private:
    char name[100];
    int klasa;
    bool velosiped;
public:
    Patnik()
    {
        strcpy(name,"");
        klasa=0;
        velosiped=false;
    }
    Patnik(char *name, int klasa, bool velosiped)
    {
        strcpy(this->name,name);
        this->klasa=klasa;
        this->velosiped=velosiped;
    }
    friend ostream& operator<<(ostream& out, Patnik &p)
    {
        out<<p.name<<endl;
        out<<p.klasa<<endl;
        out<<p.velosiped<<endl;
        out<<endl;
        return out;
    }
    bool getVelosiped() const
    {
        return velosiped;
    }
    int getKlasa() const
    {
        return klasa;
    }
};
class Voz
{
private:
    char destinacija[100];
    Patnik *patnik;
    int n;
    int dozvoleni;
public:
    Voz()
    {
        strcpy(destinacija,"");
        patnik=nullptr;
        n=0;
        dozvoleni=0;
    }
    Voz(char *destinacija, int dozvoleni)
    {
        strcpy(this->destinacija,destinacija);
        this->dozvoleni=dozvoleni;
        n=0;
        patnik=nullptr;
    }
    Voz(char *destinacija, Patnik *patnik, int n, int dozvoleni)
    {
        strcpy(this->destinacija,destinacija);
        this->n=n;
        this->dozvoleni=dozvoleni;
        this->patnik=new Patnik[n];
        for (int i=0; i<n; i++)
        {
            this->patnik[i]=patnik[i];
        }
    }
    Voz &operator+=(const Patnik  p)
    {

        Patnik *tmp=new Patnik[n+1];
        for (int i=0; i<n; i++)
        {
            tmp[i]=patnik[i];
        }
        tmp[n]=p;
        delete [] patnik;
        patnik=tmp;
        n++;
        return *this;
    }
    ~Voz()
    {
        delete [] patnik;
    }
    friend ostream& operator<<(ostream &out, Voz &v)
    {
        out<<v.destinacija<<endl;

        for(int i=0;i<v.n;i++)
            out<<v.patnik[i];

        return out;
    }
    void patniciNemaMesto()
    {
        int ostanati1=0;
        int ostanati2=0;
        int iskoristeni=0;
        for (int i=0; i<n; i++)
        {
            if (patnik[i].getVelosiped() && patnik[i].getKlasa()==1)
            {
                if (iskoristeni<dozvoleni)
                {
                    iskoristeni++;
                }
                else
                {
                    ostanati1++;
                }
            }
        }
        for (int i=0; i<n; i++)
        {
            if (patnik[i].getVelosiped() && patnik[i].getKlasa()==2)
            {
                if (iskoristeni<dozvoleni)
                {
                    iskoristeni++;
                }
                else
                {
                    ostanati2++;
                }
            }

        }
        cout << "Brojot na patnici od 1-va klasa koi ostanale bez mesto e: "
         << ostanati1 << endl;

        cout << "Brojot na patnici od 2-ra klasa koi ostanale bez mesto e: "
             << ostanati2 << endl;
    }
};
int main()
{
    Patnik p;
    char ime[100], destinacija[100];
    int n;
    bool velosiped;
    int klasa;
    int maxv;
    cin >> destinacija >> maxv;
    cin >> n;
    Voz v(destinacija, maxv);
    //cout<<v<<endl;
    for (int i = 0; i < n; i++){
        cin >> ime >> klasa >> velosiped;
        Patnik p(ime, klasa, velosiped);
        //cout<<p<<endl;
        v += p;
    }
    cout << v;
    v.patniciNemaMesto();

    return 0;
}
