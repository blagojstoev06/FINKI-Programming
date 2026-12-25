#include <iostream>
#include <cstring>
using namespace std;
class Product
{
private:
    char sifra[50];
    char name[100];
    int cena;
    bool stock;
public:
    int getCena()
    {
        return cena;
    }
    Product()
    {
        strcpy(sifra,"");
        strcpy(name,"");
        cena=0;
        stock=false;
    }
    Product(char *sifra, char *name, int cena, bool stock)
    {
        strcpy(this->sifra,sifra);
        strcpy(this->name,name);
        this->cena=cena;
        this->stock=stock;
    }
    Product(const Product &p)
    {
        strcpy(this->sifra,p.sifra);
        strcpy(this->name,p.name);
        this->cena=p.cena;
        this->stock=p.stock;
    }
    bool getStock()
    {
        return stock;
    }
};
class Market
{
private:
    char name[50];
    int n;
    Product products[100];
public:
    Market()
    {
        strcpy(name,"");
        n=0;
    }
    Market(char *name, int n, Product *products)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->products[i]=products[i];
        }
    }
    int sumOfAllProductsInStock()
    {
            int suma=0;
        for (int i=0; i<n; i++)
        {
            if (products[i].getStock())
            {
                suma+=products[i].getCena();
            }
        }
        return suma;
    }

};

int main() {

    char marketName[50];
    int n;

    cin.getline(marketName,50);
    cin >> n;
    cin.ignore();

    Product arr[100];

    for(int i = 0; i < n; i++) {

        char code[50];
        char name[100];
        int price;
        int st;

        cin.getline(code,50);
        cin.getline(name,100);
        cin >> price >> st;
        cin.ignore();

        arr[i] = Product(code,name,price,st);
    }

    Market m(marketName,n,arr);

    int result = m.sumOfAllProductsInStock();


    if(result == 0) {
        cout << "There is not a single product in stock at the market" << endl;
    }
    else{
        cout << "SUM of products in stock at the market is " << result << endl;
    }

    return 0;
}
