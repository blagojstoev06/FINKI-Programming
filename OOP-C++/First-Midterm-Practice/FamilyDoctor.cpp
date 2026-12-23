#include <iostream>
#include <cstring>
#include <iomanip>
using namespace std;
class Pacient
{
private:
    char namesurname[100];
    bool osiguran;
    int brpregledi;
public:
    char *getNameSurname()
    {
        return namesurname;
    }
    bool getOsiguran()
    {
        return osiguran;
    }
    int getPregledi()
    {
        return brpregledi;
    }
    Pacient()
    {
        strcpy(namesurname,"");
        osiguran=false;
        brpregledi=0;
    }
    Pacient(char *namesruname, bool osiguran, int brpregledi)
    {
        strcpy(this->namesurname,namesruname);
        this->osiguran=osiguran;
        this->brpregledi=brpregledi;
    }
};
class MaticenDoktor
{
private:
    char name[100];
    int n;
    Pacient pacient[200];
    double cena;
public:

    int brojPacienti()
    {
        return n;
    }
    Pacient getPacienti(int i)
    {
        return pacient[i];
    }
    double getCena()
    {
        return cena;
    }
    char *getMaticen()
    {
        return name;
    }
    MaticenDoktor()
    {
        strcpy(name,"");
        n=0;
        cena=0;
    }
    MaticenDoktor(char *name, int n, Pacient *pacient,double cena)
    {
        strcpy(this->name,name);
        this->n=n;
        this->cena=cena;
        for (int i=0; i<n; i++)
        {
            this->pacient[i]=pacient[i];
        }
    }

};
void najuspesen_doktor(MaticenDoktor *maticen,int n)
{
    double maxsuma=-1;
    int maxPregledi=-1;
    int pozicija=-1;
    for (int i=0; i<n; i++)
    {
        double zarabotka=0;
        int pregledi=0;
        for (int j=0; j<maticen[i].brojPacienti();j++)
        {
            Pacient p=maticen[i].getPacienti(j);
            pregledi+=p.getPregledi();
            if (!p.getOsiguran())
            {
                zarabotka+=p.getPregledi()*maticen[i].getCena();
            }
        }
        if (zarabotka>maxsuma || zarabotka==maxsuma && pregledi>maxPregledi)
        {
            maxsuma=zarabotka;
            maxPregledi=pregledi;
            pozicija=i;
        }
    }
    cout<<maticen[pozicija].getMaticen()<<" "<<fixed<<setprecision(2)<<maxsuma<<" "<<maxPregledi<<endl;
}
int main()
{
    int n;
    cin>>n;
    MaticenDoktor maticen_doktor[100];
    for (int i=0; i<n; i++)
    {
        char ime[100];
        int brpacienti;
        double cena;
        cin>>ime;
        cin>>brpacienti;
        cin>>cena;
        Pacient pacient[200];
        for (int j=0; j<brpacienti; j++)
        {
            char imePacient[100];
            bool osiguran;
            int pregledi;
            cin>>imePacient;
            cin>>osiguran;
            cin>>pregledi;
            pacient[j]=Pacient(imePacient,osiguran,pregledi);
        }
        maticen_doktor[i]=MaticenDoktor(ime,brpacienti,pacient,cena);
    }
najuspesen_doktor(maticen_doktor,n);
}
