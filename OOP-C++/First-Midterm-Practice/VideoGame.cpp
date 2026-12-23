#include <complex.h>
#include <iostream>
#include <cstring>
#include <ratio>
using namespace std;
class KompjuterskaIgra;
class Igrac
{
private:
    char korisnicko[15];
    int nivo;
    int poeni;
public:
    Igrac()
    {
        strcpy(korisnicko,"");
        nivo=0;
        poeni=0;
    }
    Igrac(char *korisnicko, int nivo, int poeni)
    {
        strcpy(this->korisnicko,korisnicko);
        this->nivo=nivo;
        this->poeni=poeni;
    }
    void print()
    {
        cout<<korisnicko<<" "<<nivo<<" "<<poeni<<endl;
    }
    char *getKorisnicko()
    {
        return korisnicko;
    }
    int getNivo()
    {
        return nivo;
    }
    int getPoeni()
    {
        return poeni;
    }
    friend void najdobarIgrac(KompjuterskaIgra *lista, int n);
};
class KompjuterskaIgra
{
private:
    char name[20];
    Igrac igraci[30];
    int n;
public:
    KompjuterskaIgra()
    {
        strcpy(name,"");
        n=0;
    }
    KompjuterskaIgra(char *name, Igrac *igraci, int n)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->igraci[i]=igraci[i];
        }
    }
    int najdobar()
    {
        int naj=-1;
        for (int i=0; i<n; i++)
        {
            if (igraci[i].getPoeni()>igraci[naj].getPoeni())
            {
                naj=i;
            }
        }
        return naj;
    }
    int nivo()
    {
        int niv=-1;
        for (int i=0; i<n; i++)
        {
            if (igraci[i].getNivo()>igraci[niv].getNivo())
            {
                niv=i;
            }
        }
        return niv;
    }
    friend void najdobarIgrac(KompjuterskaIgra *lista, int n);
};
void najdobarIgrac(KompjuterskaIgra *lista, int n)
{
    int igra=0;
    for (int i=0; i<n; i++)
    {
        if (lista[i].n>lista[igra].n)
        {
            igra=i;
        }
    }
    int igrac=0;
    for (int i=0; i<n; i++)
    {
        if (lista[i].najdobar()>lista[igrac].najdobar())
        {
            igrac=i;
        }
        else if (lista[i].najdobar()==lista[igrac].najdobar() && lista[i].nivo()>lista[igrac].nivo())
        {
            igrac=i;
        }
    }
    cout<<"Najdobar igrac e igracot so korisnicko ime "<<lista[igra].igraci->getKorisnicko()<<"koj ja igra igrata "<<lista[igra].name<<endl;
}
int main()
{
    int n;
    cin>>n;
    KompjuterskaIgra kompjuterska_igra[100];
    for (int i=0 ; i<n; i++)
    {
        char name[20];
        int broj;
        cin>>name>>broj;
        Igrac igraci[100];
        for (int j=0; j<broj; j++)
        {
            char name1[15];
            int nivo;
            int poeni;
            cin>>name1>>nivo>>poeni;
            igraci[j]=Igrac(name1,nivo,poeni);
        }
        kompjuterska_igra[i]=KompjuterskaIgra(name,igraci,broj);
    }
    najdobarIgrac(kompjuterska_igra,n);
}
