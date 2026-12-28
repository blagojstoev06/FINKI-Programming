#include <iostream>
#include <cstring>
using namespace std;
class Film
{
private:
    char naslov[50];
    int *ocenki;
    int n;
public:
    Film()
    {
        strcpy(naslov,"film");
        n=0;
        ocenki=nullptr;
    }
    Film(char *naslov, int *ocenki, int n)
    {
        strcpy(this->naslov,naslov);
        this->n=n;
        this->ocenki=new int[n];
        for (int i=0; i<n; i++)
        {
            this->ocenki[i]=ocenki[i];
        }
    }
   friend ostream& operator<<(ostream &out, Film &f)
    {
        out<<"Film: "<<f.naslov<<endl;
        out<<"Grades: ";
        for (int i=0; i<f.n; i++)
        {
            out<<f.ocenki[i]<<" ";
        }
        return out;
    }
    bool isFilmGood()
    {
        if (n<6)
        {
            return false;
        }
        bool imaDeset=false;
        for (int i=0; i<n; i++)
        {
            if (ocenki[i]<4)
            {
                return false;
            }
             if (ocenki[i]==10)
            {
                imaDeset=true;
            }
        }
        return imaDeset;
    }
};
int main() {
    int N;
    Film films[100];
    cin>>N;
    cin.ignore();
    for (int i=0; i<N; i++)
    {
        char naslov[50];
        int ocenki[50];
        int n;
        cin.getline(naslov,50);
        cin>>n;
        for (int j=0; j<n; j++)
        {
            cin>>ocenki[j];
        }
        cin.ignore();
        films[i]=Film(naslov,ocenki,n);
    }
    //TODO read n books
    /*
     *
     * Your code here.
     *
     * */

    int choice;
    cin >> choice;

    if (choice == 1) {
        for (int i = 0; i < N; ++i) {
            cout << films[i] << endl;
        }
    } else if (choice == 2) {
        for (int i = 0; i < N; ++i) {
            if (films[i].isFilmGood()) {
                cout << "GOOD FILM" << endl;
            } else {
                cout << "BAD FILM" << endl;
            }
        }
    } else {
        cout << "Test default constructor" << endl;
        cout << films[N+1] << endl;
    }
}

