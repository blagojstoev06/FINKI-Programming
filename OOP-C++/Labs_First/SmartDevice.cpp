#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

class InvalidMACAddressException
{

};

class InvalidDeviceNameException
{

};

class SmartDevice
{
protected:
    char name[100];
    char category[100];

public:
    SmartDevice()
    {
        strcpy(name, "");
        strcpy(category, "");
    }

    SmartDevice(string name, string category)
    {
        strcpy(this->name, name.c_str());
        strcpy(this->category, category.c_str());
    }

    void print()
    {
        cout << "SmartDevice: " << name << " - " << category << endl;
    }
};

class BluetoothModule
{
private:
    char macAddress[18];
    string pairedDevices[3];

public:
    BluetoothModule()
    {
        strcpy(macAddress, "");

        for (int i = 0; i < 3; i++)
        {
            pairedDevices[i] = "";
        }
    }

    BluetoothModule(string macAddress, string pairedDevices[])
    {
        // Прво проверка на MAC адресата
        if (macAddress.length() != 17 ||
            macAddress[0] != 'A' ||
            !isdigit(macAddress[16]))
        {
            throw InvalidMACAddressException();
        }

        strcpy(this->macAddress, macAddress.c_str());

        // Потоа проверка на имињата
        for (int i = 0; i < 3; i++)
        {
            if (pairedDevices[i].length() == 0)
            {
                throw InvalidDeviceNameException();
            }

            this->pairedDevices[i] = pairedDevices[i];
        }
    }

    char *getMacAddress()
    {
        return macAddress;
    }

    string *getPairedDevices()
    {
        return pairedDevices;
    }
};

int main()
{
    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        string name, category;
        cin >> name >> category;

        SmartDevice device(name, category);
        device.print();

        string macAddress;
        string pairedDevices[3];

        cin >> macAddress;
        for (int j = 0; j < 3; j++) {
            cin >> pairedDevices[j];
        }

        try
        {


            BluetoothModule module(macAddress,pairedDevices);
            cout << "Device " << module.getMacAddress() << " paired devices:" << endl;
            string* devices = module.getPairedDevices();

            for (int j = 0; j < 3; j++) {
                cout << devices[j] << endl;
            }
        }
        catch (InvalidMACAddressException&)
        {
            cout<<"Invalid MAC address!"<<endl;
        }
        catch (InvalidDeviceNameException&)
        {
            cout<<"Invalid paired device name!"<<endl;
        }
    }
    return 0;
}