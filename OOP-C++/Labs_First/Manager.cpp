#include <iostream>
#include <cstring>
using namespace std;
class Employee
{
protected:
    double baseSalary;
public:
    Employee()
    {
        baseSalary=0;
    }
    Employee(double baseSalary)
    {
        this->baseSalary=baseSalary;
    }
    Employee(const Employee &e)
    {
        this->baseSalary=e.baseSalary;
    }
    virtual double salary()
    {
        return baseSalary;
    }
    virtual void print()
    {
        cout<<"Employee: "<<salary()<<endl;
    }
};
class Manager:public Employee
{
private:
    double bonus;
    int teams;
public:
    Manager()
    {
        bonus=0;
        teams=0;
    }
    Manager(const Employee &e, double bonus, int teams):Employee(e)
    {
        this->bonus=bonus;
        this->teams=teams;
    }
    Manager(const Manager &m)
    {
        this->bonus=m.bonus;
        this->teams=m.teams;
    }
    double salary() override
    {
        return baseSalary+(bonus*teams);
    }
    void print() override
    {
        if (teams==0)
        {
            Employee::print();
        }
        else
        {
        cout<<"Manager: "<<salary()<<endl;
     }
    }

};



int main() {
    int n;
    cin >> n;

    Employee *employees;
    Manager *managers;

    employees = new Employee[n];
    managers = new Manager[n];

    double s, b;
    int t;

    for(int i = 0; i < n; i++){
        cin >> s;
        employees[i] = Employee(s);
    }

    for(int i = 0; i < n; i++){
        cin >> b >> t;
        managers[i] = Manager(employees[i], b, t);
    }

    int test;
    cin >> test;

    if(test == 1){
        cout << "=== Employees ===" << endl;
        for(int i = 0; i < n; i++)
            employees[i].print();
    } else {
        cout << "=== Managers ===" << endl;
        for(int i = 0; i < n; i++)
            managers[i].print();
    }

    return 0;
}