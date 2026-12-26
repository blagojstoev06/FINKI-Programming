#include <iostream>
#include <cstring>
using namespace std;
class CinemaProgram;
class Movie
{
protected:
    char title[100];
    int duration;
    int rating;
public:
    Movie()
    {
        strcpy(title,"");
        duration=0;
        rating=0;
    }
    Movie(char *title, int duration, int rating)
    {
        strcpy(this->title,title);
        this->duration=duration;
        this->rating=rating;
    }
    Movie(const Movie &m)
    {
        strcpy(this->title,m.title);
        this->duration=m.duration;
        this->rating=m.rating;
    }
    double popularity()
    {
        return duration*rating;
    }
    void display()
    {
        cout<<title<<" "<<duration<<" "<<rating<<endl;
    }
    friend void sortPrograms(CinemaProgram programs[], int n);
};
class CinemaProgram
{
private:
    char name[100];
    Movie movies[5];
    int daysRunning;
    int static num_programs;
public:
    CinemaProgram()
    {
        strcpy(name,"");
        daysRunning=0;
    }
    CinemaProgram(char *name, Movie *movies, int daysRunning)
    {
        strcpy(this->name,name);
        this->daysRunning=daysRunning;
        for (int i=0; i<5; i++)
        {
            this->movies[i]=movies[i];
        }
    }
    ~CinemaProgram(){};
    double totalPopularity()
    {
        int suma=0;
        for (int i=0; i<5; i++)
        {
            suma+=movies[i].popularity();
        }
        return suma;
    }
    void display()
    {
        cout<<name<<": "<<daysRunning<<" days."<<endl;
    }
    friend void sortPrograms(CinemaProgram programs[], int n);
};
int CinemaProgram::num_programs=0;
void sortPrograms(CinemaProgram programs[], int n)
{

    for (int i=0; i<n-1; i++)
    {
        int index=i;
        for (int j=i+1; j<n; j++)
        {
            if (programs[j].totalPopularity()>programs[index].totalPopularity())
            {
                index=j;
            }
        }
        if (index!=i)
        {
            CinemaProgram temp=programs[i];
            programs[i]=programs[index];
            programs[index]=temp;
        }
    }
    for (int i=0; i<n; i++)
    {

    programs[i].display();
    }
}
int main() {
    int n;
    cin >> n;

    CinemaProgram programs[100];

    for (int i = 0; i < n; i++) {
        char name[50];
        int days;

        cin >> name;
        cin >> days;

        Movie movies[5];

        for (int j = 0; j < 5; j++) {
            char title[50];
            int duration, rating;

            cin >> title >> duration >> rating;

            movies[j] = Movie(title, duration, rating);
        }

        programs[i] = CinemaProgram(name, movies, days);
    }

    bool shortOnly;
    cin >> shortOnly;

    sortPrograms(programs, n);

    return 0;
}