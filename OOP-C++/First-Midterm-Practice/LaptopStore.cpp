#include <iostream>
#include <cstring>
using namespace std;
class ITStore;
class Laptop
{
private:
    char firma[100];
    double inci;
    bool touch;
    int cena;
public:
    double getInci()
    {
        return inci;
    }
    bool getTouch()
    {
        return touch;
    }
    int getCena()
    {
        return cena;
    }

    Laptop()
    {
        strcpy(firma,"");
        inci=0;
        touch=false;
        cena=0;
    }
    Laptop(char *firma, double inci, bool touch, int cena)
    {
        strcpy(this->firma,firma);
        this->inci=inci;
        this->touch=touch;
        this->cena=cena;
    }
    void print()
    {
        cout<<firma<<" "<<inci<<" "<<cena<<endl;
    }
    void najeftina_ponuda(ITStore store[], int n);
};
class ITStore
{
private:
    char name[100];
    char lokacija[100];
    Laptop laptop[100];
    int n;
public:
    ITStore()
    {
        strcpy(name,"");
        strcpy(lokacija,"");
        n=0;
    }
    ITStore(char *name, char *lokacija, Laptop *laptop, int n)
    {
        strcpy(this->name,name);
        strcpy(this->lokacija,lokacija);
        this->n=n;
        for (int i=0 ;i<n;i++)
        {
            this->laptop[i]=laptop[i];
        }
    }
    void print()
    {
        cout<<name<<" "<<lokacija<<endl;
        for (int i=0; i<n; i++)
        {
            laptop[i].print();
        }
    }
    int najniska()
    {
       int min=9999999;
        for (int i=0; i<n; i++)
        {
            if (laptop[i].getCena()<min && laptop[i].getTouch())
            {
                min=laptop[i].getCena();
            }
        }
        return min;
    }
    void najeftina_ponuda(ITStore store[], int n);
};
void najeftina_ponuda(ITStore store[], int n)
{
    int index=0;
    for (int i=1; i<n; i++)
    {
        if (store[i].najniska()<store[index].najniska())
        {
            index=i;
        }
    }
    cout<<"Najeftina ponuda ima prodavnicata: "<<endl;
    cout<<store.
}
