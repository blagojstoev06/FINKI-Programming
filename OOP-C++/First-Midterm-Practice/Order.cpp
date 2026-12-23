#include <iostream>
#include <cstring>
using namespace std;
class Proizvod
{
private:
    char kod[20];
    int cena;
    int dostapni;
public:
    Proizvod()
    {
        strcpy(kod,"");
        cena=0;
        dostapni=0;
    }
    Proizvod(char *kod, int cena, int dostapni)
    {
        strcpy(this->kod,kod);
        this->cena=cena;
        this->dostapni=dostapni;
    }
    char *getKod()
    {
        return kod;
    }
    int getCena()
    {
        return cena;
    }
    int getDostapni()
    {
        return dostapni;
    }
};
class Narachka
{
private:
    char ime[15];
    Proizvod proizvodi[10];
    int naracani[10];
    int n;
public:
    Narachka()
    {
        strcpy(ime,"");
        n=0;
    }
    Narachka(char *ime, Proizvod *proizvodi, int *naracani, int n)
    {
        strcpy(this->ime,ime);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->proizvodi[i]=proizvodi[i];
            this->naracani[i]=naracani[i];
        }
    }
    char *getIme()
    {
        return ime;
    }
    Proizvod &getProizov(int i)
    {
        return proizvodi[i];
    }
    int &getNaracani(int i)
    {
        return naracani[i];
    }
    int getN()
    {
        return n;
    }
};
void pecatiFaktura(Narachka n)
{
   for (int i=0; i<n.getN(); i++)
   {
       if (n.getNaracani(i)>n.getProizov(i).getDostapni())
       {
           cout<<"Fakturata ne moze da se izgotvi"<<endl;
           return;
       }
   }
    for (int i=0; i<n.getN()-1; i++)
    {
        for (int j=i+1; j<n.getN();j++){
            if (strcmp(n.getProizov(i).getKod(),n.getProizov(j).getKod())>0)
            {
                Proizvod p=n.getProizov(i);
                n.getProizov(i)=n.getProizov(j);
                n.getProizov(j)=p;
                int x=n.getNaracani(i);
                n.getNaracani(i)=n.getNaracani(j);
                n.getNaracani(j)=x;
            }
        }
        cout<<"Fakturata za"<<n.getIme()<<endl;
        int suma=0;
        for (int i=0; i<n.getN(); i++)
        {
            cout<<n.getProizov(i).getKod()<<" "<<n.getProizov(i).getCena()<<" "<<n.getNaracani(i)<<" "<<n.getProizov(i).getCena()*n.getNaracani(i)<<endl;
            suma+=n.getProizov(i).getCena()
        }
    }
}
