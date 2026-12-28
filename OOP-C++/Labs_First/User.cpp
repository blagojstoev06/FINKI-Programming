#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
class User
{
private:
    char korisnicko[50];
    char lozinka[50];
    int brojnajavi;
public:
    User()
    {
        strcpy(korisnicko,"user");
        strcpy(lozinka,"password");
        brojnajavi=0;
    }
    User(char *korisnicko, char *lozinka, int brojnajavi)
    {
        strcpy(this->korisnicko,korisnicko);
        strcpy(this->lozinka,lozinka);
        this->brojnajavi=brojnajavi;
    }
    friend ostream& operator<<(ostream &out, User &u)
    {
        out<<u.korisnicko<<" "<<u.lozinka<<" "<<u.brojnajavi;
        return out;
    }
    bool strongPassword()
    {
        if (strlen(lozinka)<12)
        {
            return false;
        }
        int counter=0;
        for (int i=0; i<strlen(lozinka); i++)
        {
            if (!isalnum(lozinka[i]))
            {
                counter++;
            }
        }
        return counter>strlen(lozinka)/2;
    }

};
int main() {
    int n;

    User users[100];
    cin>>n;
    for (int i=0; i<n; i++)
    {
        char korisnicko[100];
        char lozinka[100];
        int broj;
        cin.ignore();
        cin>>korisnicko;
        cin>>lozinka;
        cin>>broj;
        users[i]=User(korisnicko,lozinka,broj);
    }
    //TODO read n users
    /*
     *
     * Your code here.
     *
     * */

    int choice;
    cin >> choice;

    if (choice == 1) {
        for (int i = 0; i < n; i++) {
            cout << users[i] << endl;
        }
    } else if (choice == 2) {
        for (int i = 0; i < n; i++) {
            if (users[i].strongPassword()) {
                cout << "STRONG" << endl;
            } else {
                cout << "WEEK" << endl;
            }
        }
    } else {
        cout << "Test default constructor" << endl;
        cout << users[n+1] << endl;
    }

    return 0;
}