#include <iostream>
using namespace std;
class City
{
protected:
    int cityID;
    double  baseConsumption;
public:
    City()
    {
        cityID=0;
        baseConsumption=0;
    }
    City(int cityID, double baseConsumption)
    {
        this->cityID=cityID;
        this->baseConsumption=baseConsumption;
    }
    City(const City &c)
    {
        this->cityID=c.cityID;
        this->baseConsumption=c.baseConsumption;
    }
    virtual double totalConsumption()
    {
        return baseConsumption;
    }
    virtual double efficiencyIndex()
    {
        return baseConsumption*0.9;
    }
    virtual void display(){
        {
            cout<<"ID: "<<cityID<<" - "<<"Total: "<<baseConsumption<<"MW, Efficiency: "<<efficiencyIndex()<<endl;
        }
    }
    ~City(){};
};
class SmartCity:public City
{
private:
    double solarGain;
    double windGain;
public:
    SmartCity()
    {
        solarGain=0;
        windGain=0;
    }
    SmartCity(City &c, double solarGain, double windGain):City(c)
    {
        this->solarGain=solarGain;
        this->windGain=windGain;
    }
    SmartCity(const SmartCity &s):City(s)
    {
        this->solarGain=s.solarGain;
        this->windGain=s.windGain;
    }
    double totalConsumption() override
    {
        return City::totalConsumption()-solarGain;
    }
    double efficiencyIndex() override
    {
       return  City::efficiencyIndex()+(windGain*1.1);
    }
    void display() override
    {
        if (solarGain==0 && windGain==0)
        {
            City::display();
        }
        else
        {
            cout<<"SmartCity ID: "<<City::cityID<<" - Net: "<<totalConsumption()<<"MW, Efficiency: "<<efficiencyIndex()<<endl;
        }
    }
    ~SmartCity(){};
};
int main() {
    int n, id;
    double cons, solar, wind;
    cin >> n;

    City* gradovi = new City[n];
    SmartCity* p_gradovi = new SmartCity[n];

    for (int i = 0; i < n; i++) {
        cin >> id >> cons;
        gradovi[i] = City(id, cons);
    }

    for (int i = 0; i < n; i++) {
        cin >> solar >> wind;
        p_gradovi[i] = SmartCity(gradovi[i], solar, wind);
    }

    int testCase;
    cin >> testCase;

    if (testCase == 1) {
        cout << "=== Testing City Class ===" << endl;
        for (int i = 0; i < n; i++)
            gradovi[i].display();
    } else {
        cout << "=== Testing SmartCity Class ===" << endl;
        for (int i = 0; i < n; i++)
            p_gradovi[i].display();
    }

    delete[] gradovi;
    delete[] p_gradovi;
    return 0;
}