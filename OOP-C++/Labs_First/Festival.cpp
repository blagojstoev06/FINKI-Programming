#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
class Performer
{
protected:
    char name[100];
    int songs;
    double rating;
public:
    Performer()
    {
        strcpy(name,"");
        songs=0;
        rating=0;
    }
    Performer(char *name, int songs, double rating)
    {
        strcpy(this->name,name);
        this->songs=songs;
        this->rating=rating;
    }
    Performer(const Performer &p)
    {
        strcpy(this->name,p.name);
        this->songs=p.songs;
        this->rating=p.rating;
    }
    double showScore()
    {
        return songs*rating;
    }
    virtual void display()
    {
        cout<<name<<" "<<songs<<" "<<rating<<endl;
    }
};
class Festival
{
private:
    char ime[100];
    Performer performers[4];
    int days;
    static  int num_festivals;
public:
    static int getNumFestivals()
    {
        return num_festivals;
    }
    Festival()
    {
        strcpy(ime,"");
        days=0;
        num_festivals++;
    }
    Festival(char *ime, Performer *performers, int days)
    {
        strcpy(this->ime,ime);
        this->days=days;
        num_festivals++;
        for (int i=0; i<4; i++)
        {
            this->performers[i]=performers[i];
        }

    }
    ~Festival()
    {
        num_festivals--;
    }
    double totalScore()
    {
        int suma=0;
        for (int i=0; i<4; i++)
        {
            suma+=performers[i].showScore();
        }
        return suma;
    }
    int getDays()
    {
        return days;
    }
    void display()
    {
        cout<<ime<<": "<<days<<endl;
    }
};
int Festival::num_festivals=0;
void sortFestivalsByDays(Festival festivals[], int n)
{
    for (int i=0; i<n-1; i++)
    {
        int index=i;
        for (int j=i+1; j<n; j++)
        {
            if (festivals[j].getDays()>festivals[index].getDays())
            {
                index=j;
            }
        }
        Festival tmp=festivals[i];
        festivals[i]=festivals[index];
        festivals[index]=tmp;
    }
    for (int i=0; i<n; i++)
    {
        festivals[i].display();
    }
}
int main() {

    int test_case;
    cin >> test_case;

    char performer_name[100];
    int songs;
    double rating;

    char festival_name[100];
    int days;

    if(test_case == 0) {
        cout << "Testing Performer constructors:" << endl;
        cin >> performer_name >> songs >> rating;

        Performer p1(performer_name, songs, rating);
        Performer p2(p1);

        p1.display();
        p2.display();
    }

    else if(test_case == 1) {
        cout << "Testing showScore:" << endl;
        for(int i = 0; i < 4; i++) {
            cin >> performer_name >> songs >> rating;
            Performer p(performer_name, songs, rating);
            cout << p.showScore() << endl;
        }
    }

    else if(test_case == 2) {
        cout << "Testing Festival constructor:" << endl;
        Performer performers[4];

        cin >> festival_name >> days;
        for(int i = 0; i < 4; i++) {
            cin >> performer_name >> songs >> rating;
            performers[i] = Performer(performer_name, songs, rating);
        }

        Festival f(festival_name, performers, days);
        f.display();
        cout << f.totalScore() << endl;
    }

    else if(test_case == 3) {
        cout << "Testing static field:" << endl;
        Performer performers[4];

        cin >> festival_name >> days;
        for(int i = 0; i < 4; i++) {
            cin >> performer_name >> songs >> rating;
            performers[i] = Performer(performer_name, songs, rating);
        }

        // Create 8 festivals, but only 3 should remain in scope
        for(int i = 0; i < 8; i++) {
            Festival f(festival_name, performers, days);
        }

        Festival f1(festival_name, performers, days);
        Festival f2(festival_name, performers, days);
        Festival f3(festival_name, performers, days);

        if(Festival::getNumFestivals() == 3)
            cout << "OK" << endl;
        else
            cout << "Static field error" << endl;
    }

    else if(test_case == 4) {
        cout << "Testing sort:" << endl;

        int m;
        cin >> m;
        Festival festivals[m];

        for(int i = 0; i < m; i++) {
            Performer performers[4];

            cin >> festival_name >> days;
            for(int j = 0; j < 4; j++) {
                cin >> performer_name >> songs >> rating;
                performers[j] = Performer(performer_name, songs, rating);
            }

            festivals[i] = Festival(festival_name, performers, days);
        }

        sortFestivalsByDays(festivals, m);
    }

    return 0;
}