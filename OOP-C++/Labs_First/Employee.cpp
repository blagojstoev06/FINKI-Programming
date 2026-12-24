#include <iostream>
#include <cstring>
using namespace std;
class Employee
{
    char id[100];
    char namesurname[100];
    int salary;
    bool status;
public:
    bool getStatus()
    {
        return status;
    }
    char *getName()
    {
        return namesurname;
    }
    int getSalary()
    {
        return salary;
    }
    Employee()
    {
        strcpy(id,"");
        strcpy(namesurname,"");
        salary=0;
        status=false;
    }
    Employee(char *id, char *namesurname, int salary, bool status)
    {
        strcpy(this->id,id);
        strcpy(this->namesurname,namesurname);
        this->salary=salary;
        this->status=status;
    }
    Employee(const Employee &e)
    {
        strcpy(this->id,e.id);
        strcpy(this->namesurname,e.namesurname);
        this->salary=e.salary;
        this->status=e.status;
    }
    void print()
    {
        cout<<"ID: "<<id<<" Name: "<<namesurname<<" Salary: "<<salary<<" Status: ";
        if (status)
        {
            cout<<"active"<<endl;
        }
        else
        {
            cout<<"inactive"<<endl;
        }
    }
};
class Company
{
private:
    char name[100];
    int n;
    Employee employees[100];
public:
    Company()
    {
        strcpy(name,"");
        n=0;
    }
    Company(char *name, int n, Employee *employees)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->employees[i]=employees[i];
        }
    }
    Company(const Company &c)
    {
        strcpy(this->name,c.name);
        this->n=c.n;
        for (int i=0; i<c.n; i++)
        {
            this->employees[i]=c.employees[i];

        }
    }
    void print()
    {
        cout<<"Company: "<<name<<endl;
        for (int i=0; i<n; i++)
        {
            employees[i].print();
        }
    }
    Employee getHighestPaidActiveEmployee()
    {
        int index=-1;
        for (int i=0; i<n; i++)
        {
            if (!employees[i].getStatus())
            {
                continue;
            }
            if (employees[i].getSalary()>employees[index].getSalary())
            {
                index=i;
            }
            else if (employees[i].getSalary()==employees[index].getSalary() && strcmp(employees[i].getName(),employees[index].getName())<0)
            {
                index=i;
            }
        }

        return employees[index];
    }
};
int main() {
    int testCase;
    cin >> testCase;

    if (testCase == 1) {
        // Test 1: Employee default constructor + print
        cout << "Testing Employee default constructor" << endl;
        Employee e;
        e.print();
    }
    else if (testCase == 2) {
        // Test 2: Employee constructor with arguments + print
        cout << "Testing Employee constructor with arguments" << endl;
        char id[20], name[100];
        int salary;
        bool status;
        cin >> id;
        cin.ignore();
        cin.getline(name, 100);
        cin >> salary >> status;
        Employee e(id, name, salary, status);
        e.print();
    }
    else if (testCase == 3) {
        // Test 3: Employee copy constructor
        cout << "Testing Employee copy constructor" << endl;
        Employee e1("E001", "Alice Smith", 50000, true);
        Employee e2(e1);
        cout << "Original: ";
        e1.print();
        cout << "Copy: ";
        e2.print();
    }
    else if (testCase == 4) {
        // Test 4: Company constructor + print
        cout << "Testing Company constructor + print" << endl;
        Employee employees[3] = {
            Employee("E001", "Alice Smith", 50000, true),
            Employee("E002", "Bob Jones", 60000, false),
            Employee("E003", "Charlie Brown", 55000, true)
        };
        Company c("TechCorp", 3, employees);
        c.print();
    }
    else if (testCase == 5) {
        // Test 5: Company copy constructor
        cout << "Testing Company copy constructor" << endl;
        Employee employees[2] = {
            Employee("E010", "Diana Prince", 70000, true),
            Employee("E011", "Clark Kent", 65000, true)
        };
        Company c1("HeroCorp", 2, employees);
        Company c2(c1);
        cout << "Original:" << endl;
        c1.print();
        cout << "Copy:" << endl;
        c2.print();
    }
    else if (testCase == 6) {
        // Test 6: getHighestPaidActiveEmployee - single highest
        cout << "Testing highest paid active employee" << endl;
        Employee employees[4] = {
            Employee("E001", "Alice Smith", 50000, true),
            Employee("E002", "Bob Jones", 90000, false),
            Employee("E003", "Charlie Brown", 75000, true),
            Employee("E004", "Diana Prince", 60000, true)
        };
        Company c("MegaCorp", 4, employees);
        Employee best = c.getHighestPaidActiveEmployee();
        best.print();
    }
    else if (testCase == 7) {
        // Test 7: getHighestPaidActiveEmployee - tiebreak by name
        cout << "Testing highest paid active employee" << endl;
        Employee employees[4] = {
            Employee("E001", "Zara Williams", 80000, true),
            Employee("E002", "Anna Taylor", 80000, true),
            Employee("E003", "Mike Davis", 80000, true),
            Employee("E003", "Abbe Hunt", 80000, false)
        };
        Company c("EqualPay Inc", 4, employees);
        Employee best = c.getHighestPaidActiveEmployee();
        best.print();
    }
    else if (testCase == 8) {
        cout << "Testing highest paid active employee" << endl;
        Employee employees[3] = {
            Employee("E001", "Alice Smith", 100000, false),
            Employee("E002", "Bob Jones", 100000, false),
            Employee("E003", "Charlie Brown", 30000, true)
        };
        Company c("SmallCorp", 3, employees);
        Employee best = c.getHighestPaidActiveEmployee();
        best.print();
    }
    else if (testCase == 9) {
        // Test 9: Full scenario with user input
        cout << "Testing full scenario" << endl;
        char companyName[50];
        int n;
        cin.ignore();
        cin.getline(companyName, 50);
        cin >> n;
        Employee employees[100];
        for (int i = 0; i < n; i++) {
            char id[20], name[100];
            int salary;
            bool status;
            cin >> id;
            cin.ignore();
            cin.getline(name, 100);
            cin >> salary >> status;
            employees[i] = Employee(id, name, salary, status);
        }
        Company c(companyName, n, employees);
        c.print();
        cout << "Highest paid active: ";
        c.getHighestPaidActiveEmployee().print();
    }

    return 0;
}
