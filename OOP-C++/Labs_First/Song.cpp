#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
enum Genre
{
    Pop,
    Rock,
    Jazz
};
class Listener;
class Song
{
protected:
    char title[100];
    char artist[100];
    Genre genre;
    static int totalPlays;
public:
    Song()
    {
        strcpy(title,"");
        strcpy(artist,"");
        genre=Pop;
        totalPlays++;
    }
    Song(char *title, char *artist, char *genre)
    {
        strcpy(this->title, title);
        strcpy(this->artist, artist);

        if (strcmp(genre, "Pop") == 0)
            this->genre = Pop;
        else if (strcmp(genre, "Rock") == 0)
            this->genre = Rock;
        else if (strcmp(genre, "Jazz") == 0)
            this->genre = Jazz;
    }
    Song(char *title, char *artist, Genre genre)
    {
        strcpy(this->title,title);
        strcpy(this->artist,artist);
        this->genre=genre;
        totalPlays++;
    }
    Song(const Song &s)
    {
        strcpy(this->title,s.title);
        strcpy(this->artist,s.artist);
        this->genre=s.genre;
        totalPlays++;
    }
    ~Song()
    {
        totalPlays--;
    }
    void print()
    {
        cout<<title<<"-"<<artist<<"-";
        if (genre==Pop)
        {
            cout<<"Pop";
        }
        else if (genre==Rock)
        {
            cout<<"Rock";
        }
        else if (genre==Jazz)
        {
            cout<<"Jazz";
        }
        cout<<endl;
    }
    static void incrementTotalPlays()
    {
        totalPlays++;
    }
    friend void showGenreStats(Listener listeners[], int n);
};
int Song::totalPlays=0;
class Listener
{
private:
    char name[100];
    Song playedSongs[50];
    int n;
public:
    Listener()
    {
        strcpy(name,"");
        n=0;
    }
    Listener(char *name)
    {
        strcpy(this->name,name);
        n=0;
    }
    Listener(char *name, Song *playedSongs, int n)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->playedSongs[i]=playedSongs[i];
        }
    }
    void print()
    {
        cout<<"Listener: "<<name<<endl;
        cout<<"Played songs: "<<endl;
        for (int i=0; i<n; i++)
        {
            playedSongs[i].print();
        }
        cout<<endl;

    }
    void playSong(const Song& song){
        playedSongs[n]=song;
        n++;
        Song::incrementTotalPlays();
    }
    friend void showGenreStats(Listener listeners[], int n);
};
void showGenreStats(Listener listeners[], int n)
{
    int pop=0, rock=0, jazz=0;
    for (int i=0; i<n; i++)
    {
        for (int j=0; j<listeners[i].n;j++)
        {
            if (listeners[i].playedSongs[j].genre==Pop)
            {
                pop++;
            }
            else if (listeners[i].playedSongs[j].genre==Rock)
            {
                rock++;
            }
            else if (listeners[i].playedSongs[j].genre==Jazz)
            {
                jazz++;
            }
        }
    }
    double total=pop+rock+jazz;
    if (total==0)
    {
        total=1;
    }
    double pPop = (double)pop / total * 100;
    double pRock = (double)rock / total * 100;
    double pJazz = (double)jazz / total * 100;

    cout<<"------Percentage of plays by genre:"<<endl;
    cout << "Pop: " << pPop << "%" << endl;
    cout << "Rock: " << pRock << "%" << endl;
    cout << "Jazz: " << pJazz << "%" << endl;
}
int main() {
    char testcase[100];
    cin.getline(testcase, 100);

    int n;
    cin >> n;
    cin.ignore();
    char ignore[100];
    cin.getline(ignore, 100);

    Listener listeners[100];
    for (int i = 0; i < n; ++i) {
        char name[100];
        cin >> name;
        listeners[i] = Listener(name);
    }

    int m;
    cin >> m;
    cin.ignore();
    cin.getline(ignore, 100);

    Song songs[100];
    for (int i = 0; i < m; ++i) {
        char title[100], artist[100], genre[20];
        cin.getline(title, 100);
        cin.getline(artist, 100);
        cin.getline(genre, 20);
        songs[i] = Song(title, artist, genre);
    }

    int k;
    cin >> k;
    cin.ignore();
    cin.getline(ignore, 100);

    for (int i = 0; i < k; ++i) {
        int numListener, numSong;
        cin >> numListener >> numSong;
        numListener -= 1;
        numSong -= 1;
        listeners[numListener].playSong(songs[numSong]);
    }

    if (testcase[8] == 'S') {        // Testing Song methods.
        for (int i = 0; i < m; ++i) {
            songs[i].print();
        }
        Song::incrementTotalPlays();
    } else if (testcase[8] == 'L') { // Testing Listener methods.
        for (int i = 0; i < n; ++i) {
            listeners[i].print();
        }
    } else {                         // Testing showGenreStats function.
        showGenreStats(listeners, n);
    }

    return 0;
}