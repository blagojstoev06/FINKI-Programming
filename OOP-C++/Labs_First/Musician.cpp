#include <iostream>
#include <cstring>
using namespace std;
class Musician
{
protected:
    char *name;
    char genre[50];
    double streaming;
    double incoming;
    int albums;
public:
    Musician()
    {
        name=nullptr;
        strcpy(genre,"");
        streaming=0;
        incoming=0;
        albums=0;
    }
    Musician(char *name, char *genre, double streaming, double incoming, int albums)
    {
        this->name=new char [strlen(name)+1];
        strcpy(this->name,name);
        strcpy(this->genre,genre);
        this->streaming=streaming;
        this->incoming=incoming;
        this->albums=albums;
    }
    Musician(const Musician &m)
    {
        this->name=new char [strlen(m.name)+1];
        strcpy(this->name,m.name);
        strcpy(this->genre,m.genre);
        this->streaming=m.streaming;
        this->incoming=m.incoming;
        this->albums=m.albums;
    }
    Musician &operator=(const Musician &m)
    {
        if (this!=&m)
        {
            delete [] name;
            this->name=new char [strlen(m.name)+1];
            strcpy(this->name,m.name);
            strcpy(this->genre,m.genre);
            this->streaming=m.streaming;
            this->incoming=m.incoming;
            this->albums=m.albums;

        }
        return *this;
    }
    ~Musician()
    {
        delete [] name;
    }
    virtual  double score()
    {
        double osnova=0.55*streaming+0.45*incoming;
        double mnozitel=1.0+albums*0.05;
        return osnova*mnozitel;
    }
    virtual void print()
    {
        cout<<name<<" - "<<genre<<endl;
        cout<<"Streams (avg): "<<streaming<<" M"<<endl;
        cout<<"Revenue (avg): "<<incoming<<" K"<<endl;
        cout<<"Albums: "<<albums<<endl;
        cout<<"Score: "<<Musician::score()<<endl;
    }
};
class AwardWinningMusician:Musician
{
private:
    double awardStreams;
    double awardIncoming;
    int awards;
public:
    AwardWinningMusician()
    {
        awardIncoming=0;
        awardStreams=0;
        awards=0;
    }
    AwardWinningMusician(Musician &m, double awardStreams, double awardIncoming, double awards):Musician(m)
    {
        this->awardStreams = awardStreams;
        this->awardIncoming = awardIncoming;
        this->awards = awards;
    }
    AwardWinningMusician(char *name, char *genre, double streaming, double incoming, int albums,double awardStreams, double awardIncoming,double awards):Musician(name,genre,streaming,incoming,albums)
    {
        this->awardStreams = awardStreams;
        this->awardIncoming = awardIncoming;
        this->awards = awards;
    }
    AwardWinningMusician(const AwardWinningMusician &a):Musician(a)
    {
        this->awardStreams = a.awardStreams;
        this->awardIncoming = a.awardIncoming;
        this->awards = a.awards;
    }
    AwardWinningMusician &operator=(const AwardWinningMusician &a)
    {
        if (this!=&a)
        {
            Musician::operator=(a);

            this->awardStreams = a.awardStreams;
            this->awardIncoming = a.awardIncoming;
            this->awards = a.awards;
        }
    }
    ~AwardWinningMusician(){};
    double awardScore()
    {
        double osnova=0.55*awardStreams+0.45*awardIncoming;
        double mnozitel=1.0+albums*0.05;
        return osnova*mnozitel;
    }
    double score() override
    {
        return (Musician::score()+awardScore())/2.0;
    }
    void print()
    {
        Musician::print();
        cout<<"Award Score: "<<awardScore()<<endl;
        cout<<"New Score: "<<AwardWinningMusician::score()<<endl;
    }
};
int main() {
    char name[100];
    char genre[51];
    double streams, revenue;
    int albums;
    double awardStreams, awardRevenue;
    int awards;

    Musician* musicians = new Musician[7];
    AwardWinningMusician* awMusicians = new AwardWinningMusician[7];

    int n;
    cin >> n;

    if (n == 1) {
        cout << "MUSICIANS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 7; ++i) {
            cin >> name >> genre >> streams >> revenue >> albums;
            musicians[i] = Musician(name, genre, streams, revenue, albums);
            musicians[i].print();
        }
    }
    else if (n == 2) {
        for (int i = 0; i < 7; ++i) {
            cin >> name >> genre >> streams >> revenue >> albums;
            cin >> awardStreams >> awardRevenue >> awards;
            musicians[i] = Musician(name, genre, streams, revenue, albums);
            awMusicians[i] = AwardWinningMusician(musicians[i], awardStreams, awardRevenue, awards);
        }

        cout << "MUSICIANS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 7; ++i)
            musicians[i].print();

        cout << "AWARD WINNING MUSICIANS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 7; ++i)
            awMusicians[i].print();
    }
    else if (n == 3) {
        for (int i = 0; i < 7; ++i) {
            cin >> name >> genre >> streams >> revenue >> albums;
            cin >> awardStreams >> awardRevenue >> awards;
            awMusicians[i] = AwardWinningMusician(name, genre, streams, revenue, albums,
                                                  awardStreams, awardRevenue, awards);
        }

        cout << "AWARD WINNING MUSICIANS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 7; ++i)
            awMusicians[i].print();
    }

    delete[] musicians;
    delete[] awMusicians;
}