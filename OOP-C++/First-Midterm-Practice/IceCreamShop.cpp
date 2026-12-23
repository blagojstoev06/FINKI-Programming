#include <complex.h>
#include <iostream>
#include <cstring>
using namespace std;
class IceCream
{
private:
    char *name;
    char sostav[100];
    double cena;
    int popust;
public:
    IceCream()
    {
        name=nullptr;
        strcpy(sostav,"");
        cena=0;
        popust=0;
    }
    IceCream(char *name, char *sostav, double cena)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        strcpy(this->sostav,sostav);
        this->cena=cena;
        popust=0;
    }
    IceCream(char *name, char *sostav, double cena, int popust)
    {
        this->name=new char[strlen(name)+1];
        strcpy(this->name,name);
        strcpy(this->sostav,sostav);
        this->cena=cena;
        this->popust=popust;
    }
    ~IceCream()
    {
        delete[] name;
    }
    IceCream(const IceCream &i)
    {
        this->name=new char[strlen(i.name)+1];
        strcpy(this->name,i.name);
        strcpy(this->sostav,i.sostav);
        this->cena=i.cena;
        this->popust=i.popust;
    }
    IceCream &operator=(const IceCream &i)
    {
        if (this!=&i)
        {
            delete [] name;
            this->name=new char[strlen(i.name)+1];
            strcpy(this->name,i.name);
            strcpy(this->sostav,i.sostav);
            this->cena=i.cena;
            this->popust=i.popust;
        }
        return *this;
        }
    friend  ostream &operator<<(ostream &out, IceCream &i)
    {
        out<<i.name<<": "<<i.sostav<<" "<<i.cena<<" ";
        if (i.popust>0)
        {
            out<<i.popust<<endl;
        }
        else
        {
            out<<endl;
        }
        return out;
    }
    IceCream &operator++()
    {
        popust+=5;
        return *this;
    }
    IceCream operator+(const char *dodatok)
    {
        char *novoIme=new char[strlen(name)+strlen(dodatok)+4];
        strcpy(novoIme,name);
        strcat(novoIme," + ");
        strcat(novoIme,dodatok);

        IceCream nov(novoIme, sostav,cena+10,popust);
        nov.popust=popust;

        delete [] novoIme;
        return nov;
    }

    void setDiscount(int discount)
    {
        if (discount>=0 && discount<=100)
        {
            popust=discount;
        }
    }
    void setName(char* n)
    {
        delete [] name;
        name=new char[strlen(n)+1];
        strcpy(name,n);
    }
};
class IceCreamShop
{
private:
    char imeprodavnica[50];
    IceCream *ice_cream;
    int n;
public:
    IceCreamShop(char *imeprodavnica)
    {
        strcpy(this->imeprodavnica,imeprodavnica);
        n=0;
        ice_cream=nullptr;
    }
    IceCreamShop()
    {
        strcpy(imeprodavnica,"");
        ice_cream=nullptr;
        n=0;
    }
    IceCreamShop(char *imeprodavnica, IceCream *ice_cream, int n)
    {
        strcpy(this->imeprodavnica,imeprodavnica);
        this->n=n;
        this->ice_cream=new IceCream[n];
        for (int i=0; i<n; i++)
        {
            this->ice_cream[i]=ice_cream[i];
        }
    }
    ~IceCreamShop()
    {
        delete [] ice_cream;
    }
    IceCreamShop(const IceCreamShop &ice)
    {

        strcpy(this->imeprodavnica,ice.imeprodavnica);
        this->n=ice.n;
        this->ice_cream=new IceCream[ice.n];
        for (int i=0; i<n; i++)
        {
            this->ice_cream[i]=ice.ice_cream[i];
        }
    }
    IceCreamShop &operator=(const IceCreamShop &ice)
    {
        if (this!=&ice)
        {
            delete [] ice_cream;

            strcpy(this->imeprodavnica,ice.imeprodavnica);
            this->n=ice.n;
            this->ice_cream=new IceCream[ice.n];
            for (int i=0; i<n; i++)
            {
                this->ice_cream[i]=ice.ice_cream[i];
            }
        }
        return *this;
    }
    IceCreamShop &operator+=(const IceCream &ice)
    {
        IceCream *tmp=new IceCream[n+1];
        for (int i=0; i<n; i++)
        {
            tmp[i]=ice_cream[i];
        }
        tmp[n]=ice;
        delete [] ice_cream;
        ice_cream=tmp;
        n++;
        return *this;
    }
    friend ostream &operator<<(ostream &out, IceCreamShop &ice)
    {
        out<<ice.imeprodavnica;
        for (int i=0; i<ice.n; i++)
        {
            out<<ice.ice_cream[i];
        }
        return out;
    }
};
int main() {
    char name[100];
    char ingr[100];
    float price;
    int discount;

    int testCase;

    cin >> testCase;
	cin.get();
    if(testCase == 1) {
        cout << "====== TESTING IceCream CLASS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        ic1.setDiscount(discount);
        cin.get();
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        cin >> discount;
        IceCream ic2(name, ingr, price);
        ic2.setDiscount(discount);
        cout << "OPERATOR <<" << endl;
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR ++" << endl;
        ++ic1;
        cout << ic1 << endl;
        cout << "OPERATOR +" << endl;
        IceCream ic3 = ic2 + "chocolate";
        cout << ic3 << endl;
    } else if(testCase == 2) {
        cout << "====== TESTING IceCream CONSTRUCTORS ======" << endl;
        cin.getline(name,100);
        cin.getline(ingr,100);
        cin >> price;
        //cin >> discount;
        cout << "CONSTRUCTOR" << endl;
        IceCream ic1(name, ingr, price);
        cout << ic1 << endl;
        cout << "COPY CONSTRUCTOR" << endl;
        IceCream ic2(ic1);
        cin.get();
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;
        cout << "OPERATOR =" << endl;
        ic1 = ic2;
        cin.getline(name,100);
        ic2.setName(name);
        cout << ic1 << endl;
        cout << ic2 << endl;

        cin >> discount;
        ic1.setDiscount(discount);


    } else if(testCase == 3) {
        cout << "====== TESTING IceCreamShop ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        cout << "CONSTRUCTOR" << endl;
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        cout << "OPERATOR +=" << endl;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
        	cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        cout << ics;
    } else if(testCase == 4) {
        cout << "====== TESTING IceCreamShop CONSTRUCTORS ======" << endl;
        char icsName[50];
        cin.getline(icsName,100);
        IceCreamShop ics(icsName);
        int n;
        cin >> n;
        for(int i = 0; i < n; ++i) {
            cin.get();
            cin.getline(name,100);
        	cin.getline(ingr,100);
            cin >> price;
            IceCream ic(name, ingr, price);
            ics += ic;
        }
        IceCream x("FINKI fruits", "strawberry ice cream, raspberry ice cream, blueberry ice cream", 60);
        IceCreamShop icp = ics;
        ics+=x;
        cout << ics << endl;
        cout << icp << endl;
    }


    return 0;
}

