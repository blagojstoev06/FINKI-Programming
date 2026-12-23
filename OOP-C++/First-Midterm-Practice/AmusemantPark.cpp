#include <iostream>
#include <cstring>
#include <iomanip>
using  namespace  std;
class Zabavenpark;
class Vozenje
{
private:
    char name[100];
    int vreme;
    double cena;
    bool popust;
public:
    Vozenje()
    {
        strcpy(name,"");
        vreme=0;
        cena=0;
        popust=false;
    }
    Vozenje(char *name, int vreme, double cena, bool popust)
    {
        strcpy(this->name,name);
        this->vreme=vreme;
        this->cena=cena;
        this->popust=popust;
    }
    bool getPopust()
    {
        return popust;
    }
    int getVremetraenje()
    {
        return vreme;
    }
    void print()
    {
        cout<<name<<" "<<vreme<<" "<<fixed<<setprecision(2)<<cena<<endl;
    }
    friend void najdobar_park(Zabavenpark parkovi[], int n);

};
class Zabavenpark
{
private:
    char name[100];
    char lokacija[100];
    Vozenje vozenje[100];
    int n;
public:
    Zabavenpark()
    {
        strcpy(name,"");
        strcpy(lokacija,"");
        n=0;
    }
    Zabavenpark(char *name, char *lokacija, Vozenje *vozenje, int n)
    {
        strcpy(this->name,name);
        strcpy(this->lokacija,lokacija);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->vozenje[i]=vozenje[i];
        }
    }
    int brojPopusti()
    {
        int brojPopust=0;
        for (int i=0; i<n; i++)
        {
           if (vozenje[i].getPopust())
           {
               brojPopust++;
           }
        }
        return brojPopust;
    }
    int vkupnoVreme()
    {
        int sum=0;
        for (int i=0; i<n; i++)
        {
            sum+=vozenje[i].getVremetraenje();
        }
        return sum;
    }
    char *getLokacija()
    {
        return lokacija;
    }
    char *getIme()
    {
        return name;
    }
    void print()
    {
        cout << name << " " << lokacija << endl;

        for(int i=0;i<n;i++)
        {
            vozenje[i].print();
        }
    }
    friend void najdobar_park(Zabavenpark parkovi[], int n);
};
void print(Zabavenpark parkovi[], int n)
{
    for(int i=0;i<n;i++)
    {
        parkovi[i].print();
    }
}
void najdobar_park(Zabavenpark parkovi[],int n)
{
    int indeks=0;
    for (int i=0; i<n; i++)
    {
        if (parkovi[i].brojPopusti()>parkovi[indeks].brojPopusti())
        {
            indeks=i;
        }
        else if (parkovi[i].brojPopusti()==parkovi[indeks].brojPopusti() && parkovi[i].vkupnoVreme()>parkovi[indeks].vkupnoVreme())
        {
            indeks=i;
        }
    }

    cout<<"Najdobar park: "<<parkovi[indeks].getIme()<<" "<<parkovi[indeks].getLokacija()<<endl;
}

int main()
{
    int i, j, n, broj;
    //kreiraj niza od maksimum 100 zabavni parkovi
    Zabavenpark ff[100];
    cin >> n;
    //citanje na podatocite
    for (i = 0; i < n; i++){
        char imePark[100];
        char lokacija[100];
        cin>>imePark;
        cin>>lokacija;
        cin>>broj;
        Vozenje vozenje[100];
        for (int j=0; j<broj; j++)
        {
            char ime[100];
            int vreme;
            double cena;
            int popust;
            cin >> ime;
            cin >> vreme;
            cin >> cena;
            cin >> popust;
            vozenje[j]=Vozenje(ime,vreme,cena,popust);
        }
        ff[i]=Zabavenpark(imePark,lokacija,vozenje,broj);
    }
    print(ff,n);
    najdobar_park(ff,n);

    return 0;
}
