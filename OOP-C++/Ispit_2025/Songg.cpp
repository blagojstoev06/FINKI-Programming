#include <iostream>
#include <cstring>
#include <fstream>
using namespace std;
class Song
{
protected:

    string naslov;
    string imeprezime;
    string izveduvac;
    int traenje;
public:
    Song()
    {
        naslov="";
        imeprezime="";
        izveduvac="";
        traenje=0;
    }
    Song(string naslov, string imeprezime, string izveduvac, int traenje)
    {

        this->naslov=naslov;
        this->imeprezime=imeprezime;
        this->izveduvac=izveduvac;
        this->traenje=traenje;
    }
    string getNaslov()
    {
        return naslov;
    }
    string getIme()
    {
        return imeprezime;
    }
    string getIzveduvac()
    {
        return izveduvac;
    }
    int getTraenje()
    {
        return traenje;
    }
    void setNaslov(string n)
    {
        naslov=n;
    }
    void setIme(string s)
    {
        imeprezime=s;
    }
    friend istream& operator>>(istream &in, Song &s)
    {
        getline(in>>ws, s.naslov);
        getline(in>>ws, s.imeprezime);
        getline(in>>ws, s.izveduvac);
        in>>s.traenje;
        return in;
    }
    void print(ofstream& out)
    {
        out << "Song title: " << naslov
       << ", Author: " << imeprezime
       << ", Interpreted by: " << izveduvac
       << ", " << traenje << " sek." << endl;


    }
};
class Festival
{
private:
    string name;
    string grad;
    string datum;
    Song *songs;
    int n;
public:
    Festival()
    {
        name="";
        grad="";
        datum="";
        songs=nullptr;
        n=0;
    }
    Festival(string name, string grad, string datum, Song *songs, int n)
    {
        this->name=name;
        this->grad=grad;
        this->datum=datum;
        this->n=n;
        this->songs=new Song[n];
        for (int i=0; i<n; i++)
        {
            this->songs[i]=songs[i];
        }
    }
    Festival(const Festival &f)
    {
        this->name=f.name;
        this->grad=f.grad;
        this->datum=f.datum;
        this->n=f.n;
        this->songs=new Song[f.n];
        for (int i=0; i<n; i++)
        {
            this->songs[i]=f.songs[i];
        }
    }
    Festival &operator=(const Festival &f)
    {
        if (this!=&f)
        {
            delete [] songs;
            this->name=f.name;
            this->grad=f.grad;
            this->datum=f.datum;
            this->n=f.n;
            this->songs=new Song[f.n];
            for (int i=0; i<n; i++)
            {
                this->songs[i]=f.songs[i];
            }
        }
        return *this;
    }
    ~Festival()
    {
        delete [] songs;
    }
    Festival &operator-=(Song &s)
    {
        if (n==0)
        {
            cout<<"Trying to delete from an empty list!"<<endl;
            return *this;
        }
        int count=0;
        for (int i=0; i<n; i++)
        {
            if (songs[i].getNaslov() == s.getNaslov() &&
           songs[i].getIme() == s.getIme() &&
           songs[i].getIzveduvac() == s.getIzveduvac() &&
           songs[i].getTraenje() == s.getTraenje())
            {
                count++;
            }
        }
        Song *temp=new Song[n-count];
        int j=0;
        for (int i=0; i<n; i++)
        {
            if (!(songs[i].getNaslov() == s.getNaslov() &&
           songs[i].getIme() == s.getIme() &&
           songs[i].getIzveduvac() == s.getIzveduvac() &&
           songs[i].getTraenje() == s.getTraenje()))
            {
                temp[j++]=songs[i];
            }
        }
        delete[] songs;
        songs=temp;
        n-=count;
        return *this;
    }
    friend istream& operator>>(istream& in, Festival& f)
    {
        getline(in >> ws, f.name);
        getline(in >> ws, f.grad);
        getline(in >> ws, f.datum);
        in >> f.n;

        delete[] f.songs;
        f.songs = new Song[f.n];
        for (int i = 0; i < f.n; i++)
            in >> f.songs[i];

        return in;
    }

    void print(ofstream& out)
    {
        out << "Festival: " << name << " - " << grad << ", " << datum << endl;
        for (int i = 0; i < n; i++)
            songs[i].print(out);
    }
    Festival notFromAuthor(string author)
    {
        int counter=0;
        for (int i=0; i<n; i++)
        {
            if (songs[i].getIme()!=author)
            {
                counter++;
            }
        }
        Song *novi=new Song[counter];
        int  j=0;
        for (int i=0; i<n; i++)
        {
            if (songs[i].getIme()!=author)
            {
                novi[j]=songs[i];
                j++;
            }
        }
        Festival novFestivalL(name,grad,datum,novi,counter);
        delete[] novi;
        return novFestivalL;
    }
};
void wtf() {
    ofstream fout("vlezna.txt");
    string line;
    while (getline(std::cin, line)) {
        if (line == "----"){
            break;
        }
        fout << line << endl;
    }
}

void rff(string path) {
    ifstream fin(path);
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
}


int main() {

    wtf();

    Festival festival;
    //TODO your code here
    //TODO Read the data from the file and store them in `festival`
    ifstream fin("vlezna.txt");
    fin>>festival;
    fin.close();

    //DO NOT MODIFY THE CODE BETWEEN THIS AND THE NEXT COMMENT
    string author;
    getline(cin, author);
    //DO NOT MODIFY THE CODE BETWEEN THIS AND THE PREVIOUS COMMENT

    //TODO Save the results in the files izlezna1.txt and izlezna2.txt after this line
    ofstream out1("izlezna1.txt");
    festival.print(out1);
    out1.close();

    ofstream out2("izlezna2.txt");
    Festival filtered=festival.notFromAuthor(author);
    filtered.print(out2);
    out2.close();
    //DO NOT MODIFY THE CODE BELLOW

    cout << "All the data for the festival:" << endl;
    rff("izlezna1.txt");
    cout << "Songs NOT from the author " << author << ": " << endl;
    rff("izlezna2.txt");


    return 0;
}
