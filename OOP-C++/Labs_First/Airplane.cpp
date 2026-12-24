#include <iostream>
#include <cstring>
using namespace std;
class Airplane
{
private:
    char model[20];
    int capacity;
    double maxspeed;
    int year;
public:
    Airplane()
    {
        strcpy(model,"");
        capacity=0;
        maxspeed=0;
        year=0;
    }
    Airplane(char *model, int capacity, double maxspeed, int year)
    {
        strcpy(this->model,model);
        this->capacity=capacity;
        this->maxspeed=maxspeed;
        this->year=year;
    }
    Airplane(const Airplane &a)
    {
        strcpy(this->model,a.model);
        this->capacity=a.capacity;
        this->maxspeed=a.maxspeed;
        this->year=a.year;
    }
    ~Airplane(){};
    void print()
    {
        cout<<model<<" "<<"capacity: "<<capacity<<" max speed: "<<maxspeed<<"km/h produced in: "<<year;
        if (year>2010 && maxspeed>800)
        {
            cout<<" [Modern Aircraft]"<<endl;
        }
        else
        {
            cout<<" [Older Aircraft]"<<endl;
        }
    }
};
class Pilot
{
private:
    char name[20];
    char surname[20];
    int hours;
    Airplane airplane;
public:
    Pilot()
    {
        strcpy(name,"");
        strcpy(surname,"");
        hours=0;
    }
    Pilot(char *name, char *surname, int hours, Airplane airplane)
    {
        strcpy(this->name,name);
        strcpy(this->surname,surname);
        this->hours=hours;
        this->airplane=airplane;
    }
    ~Pilot(){};
    void print()
    {
        cout<<name<<" "<<surname<<" ("<<hours<<" flight hours - ";
        if (hours>=1000)
        {
            cout<<"Experienced Pilot) "<<"flies: "<<endl;
        }
        else
        {
            cout<<"Junior Pilot) "<<"flies: "<<endl;
        }
        airplane.print();
    }
};
int main() {
    char model[20];
    int capacity;
    double maxSpeedKmh;
    int yearProduced;
    int flightHours;
    char firstName[20];
    char lastName[20];
    int testCase;

    cin >> testCase;
    cin >> model;
    cin >> capacity;
    cin >> maxSpeedKmh;
    cin >> yearProduced;
    cin >> flightHours;
    cin >> firstName;
    cin >> lastName;

    if (testCase == 1) {
        Airplane airplane(model, capacity, maxSpeedKmh, yearProduced);
        Pilot pilot(firstName, lastName, flightHours, airplane);
        pilot.print();
    }
    if (testCase == 2) {
        Airplane airplane(Airplane(model, capacity, maxSpeedKmh, yearProduced));
        Pilot pilot(firstName, lastName, flightHours, airplane);
        pilot.print();
    }

    return 0;
}