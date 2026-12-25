#include <iostream>
#include <cstring>
using namespace std;
class Driver;
class RaceResult
{
private:
    char raceName[100];
    int position;
    static int totalResults;
public:
    RaceResult()
    {
        strcpy(raceName,"");
        position=0;
    }
    RaceResult(char *raceName, int position)
    {
        strcpy(this->raceName,raceName);
        this->position=position;
    }
    RaceResult(const RaceResult &r)
    {
        strcpy(this->raceName,r.raceName);
        this->position=r.position;
    }
    void print()
    {
        cout<<raceName<<" "<<position;
    }
    static void incrementTotalResults()
    {
        totalResults++;
    }
    int getPosition()
    {
        return position;
    }
    friend void showRaceStatistics(Driver drivers[], int n, RaceResult races[], int m, int minPosition);
    static int getTotalResults()
    {
        return totalResults;
    }

};
int RaceResult::totalResults=0;
class Driver
{
private:
    char name[100];
    int number;
    RaceResult results[50];
    int n;
public:
    Driver()
    {
        strcpy(name,"");
        number=0;
        n=0;
    }
    Driver(char *name, int number, RaceResult *results, int n)
    {
        strcpy(this->name,name);
        this->n=n;
        this->number=number;
        for (int i=0; i<n; i++){
            this->results[i]=results[i];
        }
    }
    Driver(char *name)
    {
        strcpy(this->name,name);
        number=0;
        n=0;
    }
    Driver(const Driver &d)
    {
        strcpy(this->name,d.name);
        this->number=d.number;
        this->n=d.n;
        for (int i=0; i<n; i++){
            this->results[i]=d.results[i];
        }
    }
    float averagePosition()
    {
        float suma=0;
        for (int i=0; i<n; i++)
        {
            suma+=results[i].getPosition();
        }
        if (n==0)
        {
            return 0;
        }
        return suma/n;

    }
   void print(bool withResults)
    {
        cout<<"Driver Name: "<<name<<endl;
        cout<<"Driver Number: "<<number;
        cout<<" Average Position: "<<averagePosition()<<endl;
        cout<<"Total Results: "<<n<<endl;
        if (withResults){
        for (int i=0; i<n; i++)
        {
            results[i].print();
            cout<<endl;
        }
        }
    }
    void addResult(const RaceResult& result)
    {
        results[n]=result;
        n++;
        RaceResult::incrementTotalResults();
    }
    friend void showRaceStatistics(Driver drivers[], int n, RaceResult races[], int m, int minPosition);
};
void showRaceStatistics(Driver drivers[], int n, RaceResult races[], int m, int minPosition)
{

    for (int i=0; i<m; i++)
    {
        int counter=0;
        cout<<"Race: "<<races[i].raceName<<endl;
        for (int j=0; j<n; j++)
        {
            for (int k=0; k<drivers[j].n; k++)
            {
                if (strcmp(races[i].raceName,drivers[j].results[k].raceName)==0)
                {
                    drivers[j].print(false);

                    if (drivers[j].results[k].position<=minPosition)
                    {
                        counter++;
                        break;
                    }
                }


            }
        }
        double procent=0;
        if (n>0)
        {
            procent=counter*100.0/n;
        }
        else
        {
            procent=1;
        }
        cout<<"Percentage of drivers with position <= "<<minPosition<<": "<<procent<<"%"<<endl;
    }

}
void test1() {
    cout << "=== TEST 1: Basic addResult and print ===" << endl;

    Driver d("Charles Leclerc");
    d.addResult(RaceResult("Monaco GP", 1));
    d.addResult(RaceResult("Monza GP", 3));
    d.addResult(RaceResult("Spa GP", 2));

    cout << "[print with results = true]" << endl;
    d.print(true);

    cout << "[print with results = false]" << endl;
    d.print(false);
}

void test2() {
    cout << "=== TEST 2: Average Position ===" << endl;

    Driver d("Carlos Sainz");
    d.addResult(RaceResult("Bahrain GP", 4));
    d.addResult(RaceResult("Saudi GP",   2));
    d.addResult(RaceResult("Australia GP", 6));
    d.addResult(RaceResult("Japan GP", 4));

    // Expected average: (4+2+6+4)/4 = 4.0
    cout << "Expected average: 4.0" << endl;
    cout << "Computed average: " << d.averagePosition() << endl;

    Driver d2("Lando Norris");
    d2.addResult(RaceResult("Bahrain GP", 1));
    d2.addResult(RaceResult("Saudi GP", 1));

    // Expected average: (1+1)/2 = 1.0
    cout << "Expected average: 1.0" << endl;
    cout << "Computed average: " << d2.averagePosition() << endl;
}

void test3() {
    cout << "=== TEST 3: showRaceStatistics ===" << endl;

    Driver d1("Max Verstappen");
    Driver d2("Lewis Hamilton");
    Driver d3("George Russell");

    d1.addResult(RaceResult("Monaco GP", 1));
    d1.addResult(RaceResult("Silverstone GP", 4));

    d2.addResult(RaceResult("Monaco GP", 5));
    d2.addResult(RaceResult("Silverstone GP", 2));

    d3.addResult(RaceResult("Monaco GP", 3));
    d3.addResult(RaceResult("Silverstone GP", 7));

    Driver drivers[] = {d1, d2, d3};
    RaceResult races[] = {
        RaceResult("Monaco GP", 0),
        RaceResult("Silverstone GP", 0)
    };

    // minPosition=3: Monaco   → d1(1)✓ d2(5)✗ d3(3)✓ → 2/3 = 66.67%
    // minPosition=3: Silverstone → d1(4)✗ d2(2)✓ d3(7)✗ → 1/3 = 33.33%
    cout << "minPosition = 3" << endl;
    showRaceStatistics(drivers, 3, races, 2, 3);
}

void test4() {
    cout << "=== TEST 4: Copy Constructor ===" << endl;

    Driver original("Fernando Alonso");
    original.addResult(RaceResult("Bahrain GP", 2));
    original.addResult(RaceResult("Japan GP", 1));

    Driver copy(original);

    cout << "[Original]" << endl;
    original.print(true);

    cout << "[Copy — should be identical]" << endl;
    copy.print(true);

    // Modify copy — original must be unaffected
    copy.addResult(RaceResult("Monaco GP", 5));

    cout << "[Original after modifying copy — must NOT have Monaco GP]" << endl;
    original.print(true);

    cout << "[Copy after adding Monaco GP]" << endl;
    copy.print(true);

    // Same for RaceResult copy constructor
    RaceResult r1("Abu Dhabi GP", 3);
    RaceResult r2(r1);
    cout << "[RaceResult original]: "; r1.print(); cout << endl;
    cout << "[RaceResult copy]:     "; r2.print(); cout << endl;
}


void test5() {
    cout << "=== TEST 5: Edge Cases ===" << endl;

    // Driver with 0 results
    cout << "[Driver with 0 results]" << endl;
    Driver empty("No Race Driver");
    empty.print(true);
    cout << "Average position (expect 0): " << empty.averagePosition() << endl;

    // showRaceStatistics with single driver
    cout << "\n[showRaceStatistics with single driver, minPosition=1]" << endl;
    Driver solo("Solo Driver");
    solo.addResult(RaceResult("Italian GP", 1));
    Driver soloArr[] = {solo};
    RaceResult soloRaces[] = {RaceResult("Italian GP", 0)};
    // solo finished P1 <= 1 → 1/1 = 100%
    showRaceStatistics(soloArr, 1, soloRaces, 1, 1);

    // totalResults counter
    cout << "\n[Total RaceResult entries recorded across all drivers]: "
         << RaceResult::getTotalResults() << endl;
}


int main() {
    int choice;
    cin >> choice;

    switch (choice) {
        case 1: test1(); break;
        case 2: test2(); break;
        case 3: test3(); break;
        case 4: test4(); break;
        case 5: test5(); break;
        default: cout << endl;
    }

    return 0;
}