#include <iostream>
#include <cstring>
using namespace std;
class Flight
{
protected:
    char *brojlet;
    char destinacija[30];
    int rastojanie;
    int patnici;
public:
    Flight()
    {
        brojlet=nullptr;
        strcpy(destinacija,"");
        rastojanie=0;
        patnici=0;
    }
    Flight(char *brojlet, char *destinacija, int rastojanie, int patnici)
    {
        strcpy(this->destinacija,destinacija);
        this->brojlet=new char[strlen(brojlet)+1];
        strcpy(this->brojlet,brojlet);
        this->rastojanie=rastojanie;
        this->patnici=patnici;
    }
    Flight(const Flight &f)
    {
        strcpy(this->destinacija,f.destinacija);
        this->brojlet=new char[strlen(f.brojlet)+1];
        strcpy(this->brojlet,f.brojlet);
        this->rastojanie=f.rastojanie;
        this->patnici=f.patnici;
    }
    Flight &operator=(const Flight &f)
    {
        if (this!=&f)
        {
            delete [] brojlet;

            strcpy(this->destinacija,f.destinacija);
            this->brojlet=new char[strlen(f.brojlet)+1];
            strcpy(this->brojlet,f.brojlet);
            this->rastojanie=f.rastojanie;
            this->patnici=f.patnici;
        }
        return *this;
    }
    ~Flight()
    {
        delete [] brojlet;
    }
    virtual double fuelCost()
    {
        return rastojanie*2.5+patnici*0.8;
    }
    virtual  void print()
    {
        cout<<brojlet<<" -> "<<destinacija<<endl;
        cout<<"Distance: "<<rastojanie<<" km"<<endl;
        cout<<"Passengers: "<<patnici<<endl;
        cout<<"Fuel Cost: "<<Flight::fuelCost()<<endl;
    }
};
class CharteredFlight:public Flight
{
private:
    char name[50];
    double cena;
    bool privaten;
public:
    CharteredFlight()
    {
        strcpy(name,"");
        cena=0;
        privaten=false;
    }
    CharteredFlight(Flight &f,char *name, double cena, bool privaten):Flight(f)
    {
        strcpy(this->name,name);
        this->cena=cena;
        this->privaten=privaten;
    }
    CharteredFlight(char *brojlet, char *destinacija, int rastojanie, int patnici, char *name, double cena, bool privaten)
        :Flight(brojlet,destinacija,rastojanie,patnici) {
        strcpy(this->name,name);
        this->cena=cena;
        this->privaten=privaten;
    }
    CharteredFlight(const CharteredFlight &c):Flight(c)
    {
        strcpy(this->name,c.name);
        this->cena=c.cena;
        this->privaten=c.privaten;
    }
    CharteredFlight &operator=(const CharteredFlight &c)
    {
        if (this!=&c)
        {
            Flight::operator=(c);
            strcpy(this->name,c.name);
            this->cena=c.cena;
            this->privaten=c.privaten;
        }
        return *this;
    }
    ~CharteredFlight(){};
    double charterCost()
    {
        if (privaten)
        {
            return  Flight::fuelCost()*3.0+cena;
        }
        else
        {
            return Flight::fuelCost()*1.5+cena;
        }
    }
    double fuelCost() override
    {
        return (Flight::fuelCost()+charterCost())/2;
    }
    void print() override
    {
        Flight::print();
        cout<<"Company: "<<name<<endl;
        cout<<"Charter Price: "<<cena<<endl;
        cout<<"Private: ";
        if (privaten)
        {
            cout<<"Yes"<<endl;
        }
        else
        {
            cout<<"No"<<endl;
        }
        cout<<"Charter Cost: "<<charterCost()<<endl;
        cout<<"Total Cost: "<<fuelCost()<<endl;
    }
};
int main() {
    char flightNo[100], destination[30], company[50];
    int distance, passengers;
    double charterPrice;
    bool isPrivate;
    int n;
    cin >> n;

    Flight * flights = new Flight[5];
    CharteredFlight * cFlights = new CharteredFlight[5];

    if (n == 1) {
        cout << "FLIGHTS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i) {
            cin >> flightNo >> destination >> distance >> passengers;
            flights[i] = Flight(flightNo, destination, distance, passengers);
            flights[i].print();
        }
    }
    else if (n == 2) {
        for (int i = 0; i < 5; ++i) {
            cin >> flightNo >> destination >> distance >> passengers;
            cin >> company >> charterPrice >> isPrivate;
            flights[i] = Flight(flightNo, destination, distance, passengers);
            cFlights[i] = CharteredFlight(flights[i], company, charterPrice, isPrivate);
        }
        cout << "FLIGHTS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i)
            flights[i].print();
        cout << "CHARTERED FLIGHTS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i)
            cFlights[i].print();
    }
    else if (n == 3) {
        for (int i = 0; i < 5; ++i) {
            cin >> flightNo >> destination >> distance >> passengers;
            cin >> company >> charterPrice >> isPrivate;
            cFlights[i] = CharteredFlight(flightNo, destination, distance, passengers,
                                          company, charterPrice, isPrivate);
        }
        cout << "CHARTERED FLIGHTS:" << endl;
        cout << "=====================================" << endl;
        for (int i = 0; i < 5; ++i)
            cFlights[i].print();
    }

    delete [] flights;
    delete [] cFlights;
    return 0;
}