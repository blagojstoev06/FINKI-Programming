#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
class Bakery;
class Product
{
protected:
    char name[100];
    int price;
public:
    Product()
    {
        strcpy(name,"");
        price=0;
    }
    Product(char *name, int price)
    {
        strcpy(this->name,name);
        this->price=price;
    }
    char *getName()
    {
        return name;
    }
    int getPrice()
    {
        return price;
    }
    friend void printBakeriesByPrice(Bakery bakeries[], int numBakeries);
};
class Bakery
{
private:
    Product products[100];
    char name[100];
    int numProducts;
    static float discount;
    bool premium;
public:
    Bakery()
    {
        strcpy(name,"");
        numProducts=0;
        premium=0;
    }
    Bakery(Product *products, char *name, int numProducts, bool premium)
    {
        strcpy(this->name,name);
        this->numProducts=numProducts;
        this->premium=premium;
        for (int i=0; i<numProducts; i++)
        {
            this->products[i]=products[i];
        }
    }
    char *getName()
    {
        return name;
    }
   static float getDiscount()
    {
        return discount;
    }
    static void setDiscount(float d)
    {
        discount=d;
    }
   static float increaseDiscount(float increase)
    {
        discount+=increase;
        return discount;
    }
    double getTotalPrice()
    {
        double suma=0;
        for (int i=0; i<numProducts; i++)
        {
            suma+=products[i].getPrice()*(100-discount)/100;
        }
        return suma;
    }
    void print()
    {
        cout<<"Bakery: "<<name<<endl;
        for (int i=0; i<numProducts; i++)
        {
            cout<<products[i].getName()<<endl;
        }
    }
    friend void printBakeriesByPrice(Bakery bakeries[], int numBakeries);
};
float Bakery::discount = 18.0;
void printBakeriesByPrice(Bakery bakeries[], int numBakeries)
{

    for (int i=0; i<numBakeries-1; i++)
    {

        for (int j=0; j<numBakeries-i-1; j++)
        {
            if (bakeries[j].getTotalPrice()>bakeries[j+1].getTotalPrice())
            {
                Bakery temp=bakeries[j];
                bakeries[j]=bakeries[j+1];
                bakeries[j+1]=temp;
            }
        }
    }
    for (int i=0; i<numBakeries; i++)
    {
        bakeries[i].print();
    }

}
int main()
{
    int n;
    cin >> n;
    char name[30] = "Baguette";
    Product products[3];
    products[0] = Product(name, 50);
    strcpy(name, "Croissant");
    products[1] = Product(name, 70);
    strcpy(name, "Donut");
    products[2] = Product(name, 40);
    Bakery bakery(products, "Happy Bakery", 3, false);
    switch(n) {
    case 1: {
            cout << "---Testing constructors, getters, setters---" << endl;
            float d;
            cin >> d;
            Bakery::setDiscount(d);
            cout << products[2].getName() << " Discount: " << Bakery::getDiscount()
                 << " Total price: " << bakery.getTotalPrice();
            break;
    }
    case 2: {
            cout << "---Testing print method---" << endl;
            char name2[50];
            cin >> name2;
            Product products2[4];
            for (int i = 0; i < 3; ++i)
                products2[i] = products[i];
            products2[3] = Product(name2, 60);
            Bakery bakery2(products2, "Sweet Bakery", 4, false);
            bakery2.print();
            break;
    }
    case 3: {
            cout << "---Testing increaseDiscount static method---" << endl;
            float inc;
            cin >> inc;
            cout << Bakery::getDiscount() << endl;
            Bakery::increaseDiscount(inc);
            cout << Bakery::getDiscount() << endl;
            cout << bakery.getTotalPrice();
            break;
    }
    default: {
            Product products2[4];
            for (int i = 0; i < 3; ++i)
                products2[i] = products[i];
            strcpy(name, "Muffin");
            products2[3] = Product(name, 35);
            Bakery bakery2(products2, "Yummy Bakery", 4, true);
            int numBakeries;
            cin >> numBakeries;
            numBakeries += 2;
            Bakery bakeries[numBakeries];
            bakeries[0] = bakery;
            bakeries[1] = bakery2;
            bool premiumType;
            for (int i = 2; i < numBakeries; ++i) {
                char bakeryName[30];
                int numProducts;
                cin >> bakeryName >> numProducts >> premiumType;
                Product prod[numProducts];
                for (int j = 0; j < numProducts; ++j) {
                    char pname[30];
                    int price;
                    cin >> pname >> price;
                    prod[j] = Product(pname, price);
                }
                bakeries[i] = Bakery(prod, bakeryName, numProducts, premiumType);
            }
            cout << "All bakeries sorted by price: " << endl;
            printBakeriesByPrice(bakeries, numBakeries);
    }
    }
    return 0;
}