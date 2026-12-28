#include <iostream>
#include <cstring>
using namespace std;
class Contact
{
protected:
    char name[50];
    char broj[20];
    int n;
public:
    Contact()
    {
        strcpy(name,"unknown");
        strcpy(broj,"+38970000000");
        n=0;
    }
    Contact(char *name, char *broj, int n)
    {
        strcpy(this->name,name);
        strcpy(this->broj,broj);
        this->n=n;
    }
    friend ostream& operator<<(ostream &out, Contact &c)
    {
        out<<c.name<<" "<<c.broj<<" "<<c.n;
        return out;
    }
    bool validNumber()
    {
        if (broj[0]!='+' || broj[1]!='3' || broj[2]!='8' || broj[3]!='9' || strlen(broj)!=12 )
        {
            return false;
        }
        for (int i=4; i<12; i++)
        {
            if (broj[i]<'0' || broj[i]>'9'){
                return false;
            }
        }
        return true;
    }
};
int main() {

    int n;


    Contact contacts[100];

    cin>>n;
    for (int i=0; i<n; i++)
    {
        char name[50];
        char broj[20];
        int N;
        cin.ignore();
        cin>>name;
        cin>>broj;
        cin.ignore();
        cin>>N;
        contacts[i]=Contact(name,broj,N);
    }

    int choice;
    cin >> choice;

    if (choice == 1) {
        for (int i = 0; i < n; i++) {
            cout << contacts[i] << endl;
        }
    }
    else if (choice == 2) {
        for (int i = 0; i < n; i++) {
            if (contacts[i].validNumber()) {
                cout << "VALID" << endl;
            } else {
                cout << "INVALID" << endl;
            }
        }
    } else {
        cout << "Testing default constructor" << endl;
        cout << contacts[n] << endl;
    }

    return 0;
}