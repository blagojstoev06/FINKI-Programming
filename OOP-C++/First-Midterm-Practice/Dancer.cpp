#include <iostream>
#include <cstring>
using namespace std;
class Tanc
{
private:
    char imetanc[15];
    char zemja[15];
public:
    char *getTanc()
    {
        return imetanc;
    }
    char *getZemja()
    {
        return zemja;
    }
    Tanc()
    {
        strcpy(imetanc,"");
        strcpy(zemja,"");
    }
    Tanc(char *imetanc, char *zemja)
    {
        strcpy(this->imetanc,imetanc);
        strcpy(this->zemja,zemja);
    }
};
class Tancer
{
private:
    char name[20];
    char prezime[20];
    Tanc tanci[5];
public:
    char *getName()
    {
        return name;
    }
    char *getPrezime()
    {
        return prezime;
    }
    Tanc getTanci(int i)
    {
        return tanci[i];
    }
    Tancer()
    {
        strcpy(name,"");
        strcpy(prezime,"");
    }
    Tancer(char *name, char *prezime, Tanc *tanci)
    {
        strcpy(this->name,name);
        strcpy(this->prezime,prezime);
        for (int i=0; i<5; i++)
        {
            this->tanci[i]=tanci[i];
        }
    }
};
void tancuvanje(Tancer *t, int n, char *zemja)
{
    for (int i=0; i<n; i++)
    {
        for (int j=0; j<5; j++)
        {
            Tanc tan=t[i].getTanci(j);
            if (strcmp(tan.getZemja(),zemja)==0)
            {
                cout<<t[i].getName()<<" "<<t[i].getPrezime()<<", "<<tan.getTanc()<<endl;
            }
        }
    }
}
int main()
{
    int n;
    cin>>n;
    Tancer tancer[100];
    for (int i=0; i<n; i++)
    {
        char name[20];
        char prezime[20];
        cin>>name>>prezime;
        Tanc tanci[5];
        for (int j=0; j<5; j++)
        {
            char ime[20];
            char zemja[20];
            cin>>ime>>zemja;
            tanci[j]=Tanc(ime,zemja);
        }
        tancer[i]=Tancer(name,prezime,tanci);
    }
    char zemja[100];
    cin>>zemja;
    tancuvanje(tancer,n,zemja);

}
