#include <iostream>
#include <cstring>
using namespace std;
class Laptop
{
protected:
    char brend[20];
    char model[20];
    int godina;
public:
    Laptop()
    {
        strcpy(brend,"");
        strcpy(model,"");
        godina=0;
    }
    Laptop(char *brend, char *model, int godina)
    {
        strcpy(this->brend,brend);
        strcpy(this->model,model);
        this->godina=godina;
    }
    Laptop(const Laptop &l)
    {
        strcpy(this->brend,l.brend);
        strcpy(this->model,l.model);
        this->godina=l.godina;
    }
    ~Laptop(){};
    void print()
    {
        cout<<brend<<" "<<model<<" manufactured in: "<<godina<<endl;
    }
};
class Employee
{
private:
    char name[20];
    char pozicija[20];
    Laptop laptop;
public:
    Employee()
    {
        strcpy(name,"");
        strcpy(pozicija,"");
    }
    Employee(char *name, char *pozicija, Laptop laptop)
    {
        strcpy(this->name,name);
        strcpy(this->pozicija,pozicija);
        this->laptop=laptop;
    }
    ~Employee(){};
    void print()
    {
        cout<<name<<" works as "<<pozicija<<" and uses laptop: "<<endl;
        laptop.print();

    }
};
int main()
{
    char brand[20];
    char model[20];
    int year;
    char name[20];
    char position[20];

    int testCase;

    cin>>testCase;

    cin>>brand;
    cin>>model;
    cin>>year;
    cin>>name;
    cin>>position;

    if(testCase==1){
        Laptop laptop(brand,model,year);

        Employee employee(name,position,laptop);
        employee.print();
    }
    if(testCase==2){
        Laptop laptop(Laptop(brand,model,year));

        Employee employee(name,position,laptop);
        employee.print();
    }
}