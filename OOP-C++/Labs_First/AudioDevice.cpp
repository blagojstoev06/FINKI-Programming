#include <iostream>
#include <cstring>
using namespace std;
class AudioDevice
{
protected:
    double baseVolume;
public:
    AudioDevice()
    {
        baseVolume=0;
    }
    AudioDevice(double baseVolume)
    {
        this->baseVolume=baseVolume;
    }
    AudioDevice(const AudioDevice &a)
    {
        this->baseVolume=a.baseVolume;
    }
    virtual double powerOutput()
    {
        return baseVolume;
    }
    virtual double soundQuality()
    {
        return baseVolume*2;
    }
    virtual void print()
    {
        cout<<"AudioDevice: baseVolume="<<baseVolume<<" powerOutput="<<powerOutput()<<" soundQuality="<<soundQuality()<<endl;
    }
};
class StereoSystem:public AudioDevice
{
private:
    double leftBoost;
    double rightBoost;
public:
    StereoSystem()
    {

        leftBoost=0;
        rightBoost=0;
    }
    StereoSystem(const AudioDevice &a, double l, double r):AudioDevice(a)
    {
        this->leftBoost=l;
        this->rightBoost=r;
    }
    StereoSystem(const StereoSystem &s):AudioDevice(s)
    {
        this->leftBoost=s.leftBoost;
        this->rightBoost=s.rightBoost;
    }
    double leftChanel()
    {
        return baseVolume+leftBoost;
    }
    double rightChanel()
    {
        return baseVolume+rightBoost;
    }
    double powerOutput()

    {

        if (leftBoost==rightBoost)
        {
             AudioDevice::powerOutput();
        }
        else
        {

        return (leftChanel()+rightChanel())/2.0;
    }
    }
    double soundQuality()
    {
        if (leftBoost==rightBoost)
        {
             AudioDevice::soundQuality();
        }
        else
        {
        return (leftChanel()+rightChanel())*2.0;
        }
    }
    void print()
    {
        if (leftBoost==rightBoost)
        {
            AudioDevice::print();
        }
        else
        {

            cout<<"StereoSystem: "<<"baseVolume="<<baseVolume<<" leftChannel="<<leftChanel()<<" rightChannel="<<rightChanel()<<" powerOutput="<<StereoSystem::powerOutput()<<" soundQuality="<<StereoSystem::soundQuality()<<endl;
        }
    }
};
#include <iostream>
using namespace std;



//Your code here...



int main() {

    int n;
    cin >> n;

    for(int i = 0; i < n; i++) {

        int type;
        cin >> type;

        if(type == 1) {
            double b;
            cin >> b;

            AudioDevice a(b);
            a.print();
        }
        else {
            double b, l, r;
            cin >> b >> l >> r;

            AudioDevice a(b);
            StereoSystem s(a, l, r);
            s.print();
        }
    }

    return 0;
}