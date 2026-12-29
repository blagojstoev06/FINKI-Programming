#include <iostream>
#include <cstring>
using namespace std;
class InvalidCodeFormatException
{
private:
    string kod;
public:
    InvalidCodeFormatException(string kod)
    {
        this->kod=kod;
    }
    void message()
    {
        cout<<"The code " <<kod<<" is invalid doctor code format. THE CODE MUST BE 8 CHARACTERS LONG AND CANNOT CONTAIN COMMA."<<endl;
    }
};
class Doctor
{
protected:
    string name;
    string prezime;
    double plata;
    string kod;
public:
    virtual float calculateSalary()=0;
    virtual void print()=0;
    Doctor()
    {
        name="";
        prezime="";
        plata=0;
        kod="";
    }
    Doctor(string name, string prezime, double plata, string kod)
    {
        this->name=name;
        this->prezime=prezime;
        this->plata=plata;
        if (kod.length()!=8 || kod.find(',')!=string::npos)
        {
            throw InvalidCodeFormatException(kod);
        }
        this->kod=kod;
    }
    friend void findDoctorsPercentage(Doctor **doctors, int n);

};
class GeneralDoctor:public Doctor
{
private:
    int pacienti;
public:
    GeneralDoctor()
    {
        pacienti=0;
    }
    GeneralDoctor(string name, string prezime,  string kod, int pacienti):Doctor(name,prezime,0,kod)
    {
        this->pacienti=pacienti;
    }
    float calculateSalary() override
    {
        int osnovna=45000;
        int counter=0;
        for (int i=0; i<pacienti; i++)
        {
            counter++;
            if (counter==10)
            {
                osnovna+=3000;
                counter=0;
            }
        }
        return osnovna*0.93;
    }
    void print() override
    {
        cout<<"General Doctor: "<<name<<" "<<prezime<<" CODE:"<<kod<<" Salary: "<<calculateSalary()<<endl;
    }

};
class Specialist:public Doctor
{
private:
    string specijalnost;
    int intervencii;
    int iskustvo;
public:
    Specialist()
    {
        specijalnost="";
        intervencii=0;
        iskustvo=0;
    }
    Specialist(string name, string prezime, string kod, string specijalnost, int intervencii, int iskustvo):Doctor(name,prezime,0,kod)
    {
        this->specijalnost=specijalnost;
        this->intervencii=intervencii;
        this->iskustvo=iskustvo;
    }
    float calculateSalary() override
    {
        int osnovna=55000;
        int procent=osnovna*0.05;
        osnovna+=(intervencii*85)+iskustvo*procent;
        return osnovna*0.93;

    }
    void print() override
    {
        cout<<"Specialist: "<<name<<" "<<prezime<<" CODE:"<<kod<<" "<<specijalnost<<" Salary: "<<calculateSalary()<<endl;
    }
    string getSpecijalnost()
    {
        return specijalnost;
    }
};
void findDoctorsPercentage(Doctor **doctors, int n)
{
    int specijalisti = 0;

    for (int i = 0; i < n; i++)
    {
        if (dynamic_cast<Specialist*>(doctors[i]) != nullptr)
        {
            specijalisti++;
        }
    }

    int maticni = n - specijalisti;

    double procentSpec = 0;
    double procentMaticni = 0;

    if (n > 0)
    {
        procentSpec = (specijalisti * 100.0) / n;
        procentMaticni = (maticni * 100.0) / n;
    }

    cout << procentSpec << "% of the doctors are specialists and "
         << procentMaticni << "% are general doctors." << endl;
}



int main()
{
    int testCase, n;
    string name, surname, specialty, code;
    int numberOfPatients, yearsOfExperience, numberOfInterventions;
    cin >> testCase;

    if (testCase == 1)
    {
        cout << "TESTING GENERAL DOCTOR CLASS" << endl;
            Doctor *d = new GeneralDoctor("John", "Smith", "236XY@2B", 120);
            Doctor *d1 = new GeneralDoctor("Marco", "Brown", "345X!Y2B", 120);
            Doctor *d2 = new GeneralDoctor("Emily", "Johnson", "ABCD123@", 230);
            d->print();
            d1->print();
            d2->print();

        cout << "GENERAL DOCTOR CLASS OK!" << endl;
    }
    else if (testCase == 2)
    {
        cout << "TESTING SPECIALIST DOCTOR CLASS" << endl;
            Doctor *d = new Specialist("Beth", "Davis", "96Tr$$33", "Cardiologist", 45, 5);
            Doctor *d1 = new Specialist("William", "Wilson", "785#Qy2B", "Pulmonologist", 50, 7);
            Doctor *d2 = new Specialist("Micheal", "Rosen", "7896YZ$s", "Radiologist", 41, 10);
            d->print();
            d1->print();
            d2->print();
        cout << "SPECIALIST DOCTOR CLASS OK!" << endl;
    }
    else if (testCase == 3)
    {
        cout << "TESTING EXCEPTION HANDLING" << endl;
        try
        {
            Doctor *d = new GeneralDoctor("John", "Smith", "23Y@2B", 120);
            d->print();
            delete d;
        }
        catch (InvalidCodeFormatException &e)
        {
            e.message();
        }

        cout << "EXCEPTION HANDLING OK!" << endl;
    }
    else if (testCase == 4)
    {
        cout << "TESTING EXCEPTION HANDLING" << endl;
        try
        {
            Doctor *d = new Specialist("Beth", "Davis", "9,R$$334", "Cardiologist", 45, 5);
            d->print();
            delete d;
        }
        catch (InvalidCodeFormatException &e)
        {
            e.message();
        }
        cout << "EXCEPTION HANDLING OK!" << endl;
    }
    else if (testCase == 5)
    {
        cout << "TESTING EXCEPTION HANDLING" << endl;
        try
        {
            Doctor *d = new Specialist("Beth", "Davis", "9,R$$334", "Cardiologist", 45, 5);
            d->print();
            delete d;
        }
        catch (InvalidCodeFormatException &e)
        {
            e.message();
        }
            try
            {
                Doctor *d1 = new Specialist("William", "Wilson", "785#Qy2B", "Pulmonologist", 50, 7);
                d1->print();
                delete d1;
            }
        catch (InvalidCodeFormatException &e)
        {
            e.message();
        }
        try
        {
            Doctor *d2 = new Specialist("Beth", "Davis", "96Tr,", "Cardiologist", 45, 5);
            d2->print();
            delete d2;
        }
        catch (InvalidCodeFormatException &e)
        {
            e.message();
        }

        cout << "EXCEPTION HANDLING OK!" << endl;
    }
    else
    {
        cout << "INTEGRATION TEST AND TESTING GLOBAL FUNCTION!" << endl;
        cin >> n;
        Doctor **doctors = new Doctor *[n];
        int count=0;
        for (int i = 0; i < n; i++)
        {
            int t;
            cin >> t;
            cin >> name >> surname;
            cin >> code;
            try
            {
            if (t == 1) // General doctor
            {
                cin >> numberOfPatients;

                    doctors[count] = new GeneralDoctor(name, surname, code, numberOfPatients);

            }
            else // Specialist
            {
                cin >> specialty;
                cin >> numberOfInterventions >> yearsOfExperience;

                doctors[count] = new Specialist(name, surname, code, specialty, numberOfInterventions, yearsOfExperience);
            }
                count++;
            }
            catch (InvalidCodeFormatException &e)
            {
                e.message();
            }
        }
        n=count;
        cout << "LIST OF ALL DOCTORS: " << endl;
        for (int i = 0; i < n; i++)
        {
            doctors[i]->print();
        }
        findDoctorsPercentage(doctors, n);
        for (int i = 0; i < n; i++)
        {
            delete doctors[i];
        }
        delete[] doctors;
    }
    return 0;
}