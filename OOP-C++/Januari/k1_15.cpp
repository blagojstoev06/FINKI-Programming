#include <iostream>
#include <cstring>
using namespace std;
class SkiLift
{
private:
    char name[15];
    int korisnici;
    bool funkcija;
public:
    char *getName()
    {
        return name;
    }
    int getKorisnici()
    {
        return korisnici;
    }
    bool getFunkcija()
    {
        return funkcija;
    }
    SkiLift()
    {
        strcpy(name,"");
        korisnici=0;
        funkcija=0;
    }
    SkiLift(char *name, int korisnici, bool funkcija)
    {
        strcpy(this->name,name);
        this->korisnici=korisnici;
        this->funkcija=funkcija;
    }
};
class SkiCenter
{
private:
    char ime[20];
    char drzava[20];
    SkiLift ski_lift[20];
    int n;
public:
    char *getIme()
    {
        return ime;
    }
    char *getDrzava()
    {
        return drzava;
    }

    SkiCenter()
    {
        strcpy(ime,"");
        strcpy(drzava,"");
        n=0;
    }
    SkiCenter(char *ime, char *drzava, SkiLift *ski_lift, int n)
    {
        strcpy(this->ime,ime);
        strcpy(this->drzava,drzava);
        this->n=n;
        for (int i=0 ;i<n; i++)
        {
            this->ski_lift[i]=ski_lift[i];
        }
    }
    int getLiftovi()
    {
        return n;
    }
    SkiLift getLift(int i)
    {
        return ski_lift[i];
    }

};
void najgolemKapacitet(SkiCenter *sc, int n)
{
    int maxKapacitet=-1;
    int pozicija=0;
    for (int i=0; i<n; i++)
    {
        int vkupno=0;
        for (int j=0; j<sc[i].getLiftovi(); j++)
        {
            SkiLift lift=sc[i].getLift(j);
            if (lift.getFunkcija())
            {
                vkupno+=lift.getKorisnici();
            }
        }
        if (vkupno>maxKapacitet || maxKapacitet==vkupno && sc[i].getLiftovi()>sc[pozicija].getLiftovi())
        {
            maxKapacitet=vkupno;
            pozicija=i;
        }
    }
}
