#include <iostream>
#include  <cstring>
using namespace std;
class Voz
{
private:
    char relacija[50];
    float km;
    int patnici;
public:
    Voz()
    {
        strcpy(relacija,"");
        km=0;
        patnici=0;
    }
    Voz(char *relacija, float km, int patnici)
    {
        strcpy(this->relacija,relacija);
        this->km=km;
        this->patnici=patnici;
    }
    char *getRelacija() {
        return relacija;
    }

    float getKilometri() {
        return km;
    }
};
class ZeleznickaStanica
{
private:
    char grad[20];
    Voz vozovi[30];
    int brojvozovi;
public:
    ZeleznickaStanica()
    {
        strcpy(grad,"");
        brojvozovi=0;

    }
    ZeleznickaStanica(char *grad, Voz *vozovi, int brojvozovi)
    {
        strcpy(this->grad,grad);
        this->brojvozovi=brojvozovi;
        for (int i=0; i<brojvozovi; i++)
        {
            this->vozovi[i]=vozovi[i];
        }
    }
char *getGrad()
    {
        return grad;
    }
    int getBroj()
    {
        return brojvozovi;
    }
    Voz getVozovi(int i)
    {
        return vozovi[i];
    }
};
void najkratkaRelacija(ZeleznickaStanica *zs, int n, char *grad)
{
    for (int i=0; i<n; i++)
    {
        if (strcmp(zs[i].getGrad(),grad)==0)
        {
            Voz naj=zs[i].getVozovi(0);
            for (int j=1; j<zs[i].getBroj();j++)
            {
                if (zs[i].getVozovi(j).getKilometri()<=naj.getKilometri())
                {
                    naj=zs[i].getVozovi(j);
                }
            }
            cout<<"Najkratka relacija: "<<naj.getRelacija()<<" ("<<naj.getKilometri()<<" km)"<<endl;
        }
    }
}
int main()
{
    int n;
    cin >> n;

    ZeleznickaStanica stanici[30];

    for(int i = 0; i < n; i++) {

        char grad[20];
        int brojVozovi;

        cin >> grad;
        cin >> brojVozovi;

        Voz vozovi[30];

        for(int j = 0; j < brojVozovi; j++) {

            char relacija[50];
            float kilometri;
            int patnici;

            cin >> relacija >> kilometri >> patnici;

            vozovi[j] = Voz(relacija, kilometri, patnici);
        }

        stanici[i] = ZeleznickaStanica(grad, vozovi, brojVozovi);
    }

    char grad[20];
    cin >> grad;

    najkratkaRelacija(stanici, n, grad);
}
