#include <iostream>
#include <cstring>
using namespace std;
class Pica
{
private:
    char name[15];
    int cena;
    char *sostojki;
    int namaluvanjeprocenti;
public:
    Pica()
    {
        strcpy(name,"");
        cena=0;
        namaluvanjeprocenti=0;
        sostojki=nullptr;
    }
    Pica(char *name, int cena, char *sostojki, int namaluvanje)
    {
        strcpy(this->name,name);
        this->cena=cena;
        this->namaluvanjeprocenti=namaluvanje;
        this->sostojki=new char[strlen(sostojki)+1];
        strcpy(this->sostojki,sostojki);
    }
    Pica(const Pica &p)
    {
        strcpy(this->name,p.name);
        this->cena=p.cena;
        this->namaluvanjeprocenti=p.namaluvanjeprocenti;
        this->sostojki=new char[strlen(p.sostojki)+1];
        strcpy(this->sostojki,p.sostojki);
    }
    Pica &operator=(const Pica &p)
    {
        if (this!=&p)
        {
            delete [] sostojki;
            this->sostojki=new char[strlen(p.sostojki)+1];
            strcpy(this->sostojki,p.sostojki);
            strcpy(this->name,p.name);
            this->cena=p.cena;
            this->namaluvanjeprocenti=p.namaluvanjeprocenti;
        }
        return *this;
    }
    ~Pica()
    {
        delete [] sostojki;
    }
    void pecati()
    {
        cout<<name<<" - "<<sostojki<<", "<<cena;
    }
    bool istiSe(const Pica &p)
    {
        return strcmp(sostojki,p.sostojki)==0;
    }
    int getNamaluvanje()
    {
        return namaluvanjeprocenti;
    }
    int getCena()
    {
        return cena;
    }
    char *getIme()
    {
        return name;
    }
};
class Picerija
{
private:
    char ime[15];
    Pica *pici;
    int brojpici;
public:
    Picerija(char *ime)
    {
        strcpy(this->ime,ime);
        pici=nullptr;
        brojpici=0;
    }
    Picerija()
    {
        strcpy(ime,"");
        pici=nullptr;
        brojpici=0;
    }
    Picerija(char *ime, Pica *pici, int brojpici)
    {
        strcpy(this->ime,ime);
        this->brojpici=brojpici;
        this->pici=new Pica[brojpici];
        for (int i=0; i<brojpici; i++)
        {
            this->pici[i]=pici[i];
        }
    }
    ~Picerija()
    {
        delete [] pici;
    }
    Picerija(const Picerija &p)
    {
        strcpy(this->ime,p.ime);
        this->brojpici=p.brojpici;
        this->pici=new Pica[p.brojpici];
        for (int i=0; i<p.brojpici; i++)
        {
            this->pici[i]=p.pici[i];
        }
    }
    char *getIme()
    {
        return ime;
    }
    Picerija operator=(const Picerija &p)
    {
        if (this!=&p)
        {
            delete [] pici;
            strcpy(this->ime,p.ime);
            this->brojpici=p.brojpici;
            this->pici=new Pica[p.brojpici];
            for (int i=0; i<p.brojpici; i++)
            {
                this->pici[i]=p.pici[i];
            }
        }
        return *this;
    }
    void dodadi(Pica P)
    {
        for (int i=0; i<brojpici; i++)
        {
            if (pici[i].istiSe(P))
            {
                pici[i]=P;   // иста пица: само се заменува
                return;
            }
        }
        Pica *tmp=new Pica[brojpici+1];
        for (int i=0; i<brojpici; i++)
        {
            tmp[i]=pici[i];
        }
        tmp[brojpici]=P;
        delete [] pici;
        pici=tmp;
        brojpici++;
    }
    Picerija &operator+=(const Pica &p)
    {
        dodadi(p);
        return *this;
    }
    void piciNaPromocija()
    {
        for (int i=0; i<brojpici; i++)
        {
            if (pici[i].getNamaluvanje()>0)
            {
                pici[i].pecati();
                int novaCena=pici[i].getCena()-pici[i].getCena()*pici[i].getNamaluvanje()/100;
                cout<<" "<<novaCena<<endl;
            }
        }
    }
    void setIme(char *I)
    {
        strcpy(ime,I);
    }
};

int main() {

    int n;
    char ime[15];
    cin >> ime;
    cin >> n;

    Picerija p1(ime);
    for (int i = 0; i < n; i++){
        char imp[100];
        cin.get();
        cin.getline(imp, 100);
        int cena;
        cin >> cena;
        char sostojki[100];
        cin.get();
        cin.getline(sostojki, 100);
        int popust;
        cin >> popust;
        Pica p(imp, cena, sostojki, popust);
        p1+=p;
    }

    Picerija p2 = p1;
    cin >> ime;
    p2.setIme(ime);
    char imp[100];
    cin.get();
    cin.getline(imp, 100);
    int cena;
    cin >> cena;
    char sostojki[100];
    cin.get();
    cin.getline(sostojki, 100);
    int popust;
    cin >> popust;
    Pica p(imp, cena, sostojki, popust);
    p2+=p;

    cout << p1.getIme() << endl;
    cout << "Pici na promocija:" << endl;
    p1.piciNaPromocija();

    cout << p2.getIme() << endl;
    cout << "Pici na promocija:" << endl;
    p2.piciNaPromocija();

    return 0;
}
