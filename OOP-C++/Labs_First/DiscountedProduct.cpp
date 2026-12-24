#include <iostream>
#include <cstring>
using namespace std;
class Product
{
protected:
    double price;
public:
    Product()
    {
        price=0;
    }
    Product(double price)
    {
        this->price=price;
    }
    Product(const Product &p)
    {
        this->price=p.price;
    }
    virtual double finalPrice()
    {
        return price;
    }
    virtual void print()
    {
       cout<<"Product price: "<<price<<endl;
    }
};
class DiscountedProduct:public Product
{
private:
    double discount;
public:
    DiscountedProduct()
    {
        discount=0;
    }
    DiscountedProduct(const Product &p, double discount):Product(p)
    {
        this->discount=discount;
    }
    DiscountedProduct(const DiscountedProduct &d):Product()
    {
        this->discount=d.discount;
    }
    double finalPrice()
    {
        if (discount==0)
        {
            Product::finalPrice();
        }
        else{
        return price-(price*discount/100);
    }
    }
    void print()
    {
       if (discount==0)
       {
           Product::print();
       }
        else
        {
            cout<<"Discounted product price: "<<finalPrice()<<endl;
        }
    }
};

int main() {
    int n;
    double price, discount;

    Product *products;
    DiscountedProduct *discounted;

    cin >> n;

    products = new Product[n];
    discounted = new DiscountedProduct[n];

    for (int i = 0; i < n; i++) {
        cin >> price;
        products[i] = Product(price);
    }

    for (int i = 0; i < n; i++) {
        cin >> discount;
        discounted[i] = DiscountedProduct(products[i], discount);
    }

    int testCase;
    cin >> testCase;

    if (testCase == 1) {
        cout << "===Testiranje na klasata Product===" << endl;
        for (int i = 0; i < n; i++)
            products[i].print();
    } else {
        cout << "===Testiranje na klasata DiscountedProduct===" << endl;
        for (int i = 0; i < n; i++)
            discounted[i].print();
    }

    delete[] products;
    delete[] discounted;

    return 0;
}