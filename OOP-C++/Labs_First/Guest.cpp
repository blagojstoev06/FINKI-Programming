#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
class Guest;
class Movie
{
protected:
    char title[100];
    char genre[100];
    static int totalWatchedMovies;
public:
    Movie()
    {
        strcpy(title,"");
        strcpy(genre,"");
    }
    Movie(char *title, char *genre)
    {
        strcpy(this->title,title);
        strcpy(this->genre,genre);
    }
    Movie(const Movie &m)
    {
        strcpy(this->title,m.title);
        strcpy(this->genre,m.genre);
    }
    void print()
    {
        cout<<title<<endl;
        cout<<genre<<endl;
    }
    static int incrementTotalWatchedMovies()
    {
        return totalWatchedMovies++;
    }
    friend void showMoviePopularity(Guest guests[], int n, Movie movies[], int m);
};
int Movie::totalWatchedMovies=0;
class Guest
{
private:
    char name[100];
    Movie watchedmovies[50];
    int n;
public:
    Guest()
    {
        strcpy(name,"");
        n=0;
    }
    Guest(char *name)
    {
        strcpy(this->name,name);
        n=0;
    }
    Guest(char *name, int n, Movie *watchedmovies)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->watchedmovies[i]=watchedmovies[i];
        }
    }
    void print()
    {
        cout<<"Guest: "<<name<<endl;
        cout<<"Watched movies: "<<endl;
        for (int i=0; i<n; i++)
        {
            watchedmovies[i].print();
        }
    }
    void watchMovie(const Movie& movie)
    {
        watchedmovies[n]=movie;
        n++;
        Movie::incrementTotalWatchedMovies();
    }
    friend void showMoviePopularity(Guest guests[], int n, Movie movies[], int m);
};
void showMoviePopularity(Guest guests[], int n, Movie movies[], int m)
{
    for (int i=0; i<m; i++)
    {
        int counter=0;
        for (int j=0; j<n; j++)
        {
            for (int k=0; k<guests[j].n; k++)
            {
                if (strcmp(movies[i].title,guests[j].watchedmovies[k].title)==0)
                {
                    counter++;
                    break;
                }
            }

        }
        double precent=0;
        if (n>0)
        {
            precent=100.0*counter/n;
        }
        movies[i].print();
        cout << "Percentage of guests who watched this movie: " << precent << "%" << endl;
    }
    double average=0;
    if (n>0 && m>0)
    {
        average=100.0*Movie::totalWatchedMovies/(n*m);
    }
    cout << "Average watch rate: " << average << "%" << endl;
}
int main() {
    char testcase[100];
    cin.getline(testcase, 100);

    int n;
    cin >> n;
    cin.ignore();

    char ignore[100];
    cin.getline(ignore, 100);
    Guest guests[100];
    for (int i = 0; i < n; ++i) {
        char name[100];
        cin.getline(name,100);
        guests[i] = Guest(name);
    }

    int m;
    cin >> m;
    cin.ignore();

    cin.getline(ignore, 100);
    Movie movies[100];
    for (int i = 0; i < m; ++i) {
        char title[100], genre[100];
        cin.getline(title, 100);
        cin.getline(genre, 100);
        movies[i] = Movie(title, genre);
    }

    int k;
    cin >> k;
    cin.ignore();

    cin.getline(ignore, 100);
    for (int i = 0; i < k; ++i) {
        int numGuest, numMovie;
        cin >> numGuest >> numMovie;
        numGuest -= 1;
        numMovie -= 1;
        guests[numGuest].watchMovie(movies[numMovie]);
    }

    if (testcase[8] == 'M') {        // Testing Movie methods
        for (int i = 0; i < m; ++i)
            movies[i].print();
        Movie::incrementTotalWatchedMovies();
    } else if (testcase[8] == 'G') { // Testing Guest methods
        for (int i = 0; i < n; ++i)
            guests[i].print();
    } else {                         // Testing showMoviePopularity
        showMoviePopularity(guests, n, movies, m);
    }

    return 0;
}