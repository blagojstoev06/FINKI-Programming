#include <iostream>
#include <cstring>
using namespace std;
enum  Tip{
    LINUX=1,
    UNIX=2,
    WINDOWS=3
};
class OperativenSistem
{
private:
    char *name;
    float verzija;
    Tip tip;
    float golemina;
public:
    OperativenSistem()
    {
        name=nullptr;
        verzija=0;
        golemina=0;
        tip=LINUX;
    }
    OperativenSistem(char *name,float verzija, Tip tip, float golemina)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        this->verzija=verzija;
        this->tip=tip;
        this->golemina=golemina;
    }
    OperativenSistem(const OperativenSistem &o)
    {
        this->name=new char[strlen(o.name)+1];
        strcpy(this->name,o.name);
        this->verzija=o.verzija;
        this->tip=o.tip;
        this->golemina=o.golemina;
    }
    OperativenSistem &operator=(const OperativenSistem &o)
    {
        if (this!=&o)
        {
            delete [] name;

            this->name=new char[strlen(o.name)+1];
            strcpy(this->name,o.name);
            this->verzija=o.verzija;
            this->tip=o.tip;
            this->golemina=o.golemina;
        }
        return *this;
    }
    ~OperativenSistem()
    {
        delete [] name;
    }
    void pecati()
    {
        cout<<"Ime: "<<name<<" Verzija: "<<verzija<<" Tip: "<<tip;
        cout<<" Golemina:"<<golemina<<"GB"<<endl;
    }
    bool ednakviSe(const OperativenSistem &o)
    {
        return strcmp(name,o.name)==0 && verzija==o.verzija && tip==o.tip && golemina==o.golemina;
    }
    int sporediVerzija(const OperativenSistem &os)
    {
         if (verzija<os.verzija)
        {
            return -1;
        }
        else if (verzija>os.verzija)
        {
            return 1;
        }
        else
        {
                return 0;
        }

    }
    bool istaFamilija(const OperativenSistem &sporedba)
    {
        return  (strcmp(name,sporedba.name)==0 && tip==sporedba.tip);
    }
};
class Repozitorium
{
private:
    char ime[20];
    OperativenSistem *operativen_sistem;
    int n;
public:
     Repozitorium(const char *ime)
    {
        strcpy(this->ime,ime);
         operativen_sistem=nullptr;
         n=0;
    }
    ~Repozitorium()
     {

         delete [] operativen_sistem;
     }
    void pecatiOperativniSistemi()
     {
         cout<<"Repozitorium: "<<ime<<endl;
         for (int i=0; i<n; i++)
         {
             operativen_sistem[i].pecati();
         }
     }
    void izbrishi(const OperativenSistem &operativenSistem)
     {
         int index=-1;
         for (int i=0; i<n; i++)
         {
             if (operativen_sistem[i].ednakviSe(operativenSistem))
             {
                 index=i;
                 break;
             }
         }
         if (index==-1)
         {
             return;
         }
         OperativenSistem *tmp=new OperativenSistem[n-1];
         int j=0;
         for (int i=0; i<n; i++)
         {
             if (i!=index)
             {
                 tmp[j++]=operativen_sistem[i];
             }
         }
         delete [] operativen_sistem;
         operativen_sistem=tmp;
         n--;
     }
    void dodadi(const OperativenSistem &nov)
     {
         for (int i=0; i<n; i++)
         {
             if (operativen_sistem[i].istaFamilija(nov))
             {
                 if (operativen_sistem[i].sporediVerzija(nov)==-1)
                 {
                     operativen_sistem[i]=nov;
                     return;
                 }
             }
         }

         OperativenSistem *tmp=new OperativenSistem[n+1];
         for (int i=0; i<n; i++)
         {
             tmp[i]=operativen_sistem[i];
         }
         tmp[n]=nov;
         delete [] operativen_sistem;
         operativen_sistem=tmp;
         n++;

     }
};
int main() {
    char repoName[20];
    cin>>repoName;
    Repozitorium repozitorium=Repozitorium(repoName);
    int brojOperativniSistemi = 0;
    cin>>brojOperativniSistemi;
    char ime[20];
    float verzija;
    int tip;
    float golemina;
    for (int i = 0; i<brojOperativniSistemi; i++){
        cin>>ime;
        cin>>verzija;
        cin>>tip;
        cin>>golemina;
        OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
        repozitorium.dodadi(os);
    }

    repozitorium.pecatiOperativniSistemi();
    cin>>ime;
    cin>>verzija;
    cin>>tip;
    cin>>golemina;
    OperativenSistem os = OperativenSistem(ime, verzija, (Tip)tip, golemina);
    cout<<"=====Brishenje na operativen sistem====="<<endl;
    repozitorium.izbrishi(os);
    repozitorium.pecatiOperativniSistemi();
    return 0;
}
