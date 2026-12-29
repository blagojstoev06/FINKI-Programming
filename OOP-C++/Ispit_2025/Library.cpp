#include <iostream>
#include <cstring>
using namespace std;
class Library
{
protected:
    string name;
    string grad;
    double cena;
    bool vikend;
public:
    bool getVikend()
    {
        return vikend;
    }
    virtual  void printDetail()=0;
    virtual double calculateMembershipCardCost()=0;
    Library()
    {
        name="";
        grad="";
        cena=0;
        vikend=false;
    }
    Library(string name, string grad, double cena, bool vikend)
    {
        this->name=name;
        this->grad=grad;
        this->cena=cena;
        this->vikend=vikend;
    }
    friend int findMostExpensiveNationalLibrary(Library **l, int n);
};
class AcademicLibrary:public Library
{
private:
    bool istrazuvanja;
    int n;
public:
    AcademicLibrary()
    {
        istrazuvanja=false;
        n=0;
    }
    AcademicLibrary(string name, string grad, double cena, bool vikend,bool istrazuvanja, int n):Library(name,grad,cena,vikend)
    {
        this->istrazuvanja=istrazuvanja;
        this->n=n;
    }
    double calculateMembershipCardCost() override
    {
        double suma=cena;
        if (istrazuvanja)
        {
            suma=cena*1.24;
        }
        return suma+n*6;
    }
    void printDetail() override
    {
        cout<<name<<" - (Academic) "<<grad<<" "<<n<<" "<<calculateMembershipCardCost()<<endl;
    }
};
class NationalLibrary:public Library
{
private:
    bool edukativna;
    int rakopisi;
public:
    NationalLibrary()
    {
        edukativna=false;
        rakopisi=0;
    }
    NationalLibrary(string name, string grad, double cena, bool vikend, bool edukativna, int rakopisi):Library(name,grad,cena,vikend)
    {
        this->edukativna=edukativna;
        this->rakopisi=rakopisi;
    }
    double calculateMembershipCardCost() override
    {
        double suma=cena;
        if (edukativna)
        {
            suma=cena*0.93;
        }
        return suma+rakopisi*15;
    }
    void printDetail() override
    {
        cout<<name<<" - (National) "<<grad<<" "<<rakopisi<<" "<<calculateMembershipCardCost()<<endl;
    }

};
int findMostExpensiveNationalLibrary(Library **l, int n)
{
    int maxcena=0;
    int index=-1;
    for (int i=0; i<n; i++)
    {
        NationalLibrary *nl=dynamic_cast<NationalLibrary*>(l[i]);
        if (nl!=nullptr)
        {
            if (nl->calculateMembershipCardCost()>maxcena)
            {
                maxcena=nl->calculateMembershipCardCost();
                index=i;
            }
            else if (nl->calculateMembershipCardCost()==maxcena)
            {
                if (l[i]->getVikend())
                {
                    index=i;
                }
            }
        }
    }
    return index;
}

int main() {
    int n, testCase, type;
    cin >> testCase >> n;
    cin.ignore();

    Library** m = new Library*[n];

    for (int i = 0; i < n; ++i) {
        string name;
        string city;
        float base_price;
        bool weekend_working;

        cin >> type;
        cin.ignore();
        getline(cin, name);
        getline(cin, city);
        cin >> base_price;
        cin.ignore();
        cin >> weekend_working;
        cin.ignore();

        if (type == 1) {
            bool open_cooperation;
            int specialized_articles;

            cin >> open_cooperation >> specialized_articles;
            cin.ignore();

            m[i] = new AcademicLibrary(name, city, base_price, weekend_working, open_cooperation, specialized_articles);
        } else {
            bool cultural_program;
            int national_articles;

            cin >> cultural_program >> national_articles;
            cin.ignore();

            m[i] = new NationalLibrary(name, city, base_price, weekend_working, cultural_program, national_articles);
        }
    }

    if(testCase == 1){
        cout << "Abstract and child classes OK" << endl;
    }
    else if(testCase == 2){
        for(int i = 0; i < n; i++){
            cout << m[i]->calculateMembershipCardCost() << endl;
        }
        cout << "calculateMembershipCardCost method OK" << endl;
    }
    else if(testCase == 3){
        for(int i = 0; i < n; i++){
            m[i]->printDetail();
        }
        cout << "printDetail method OK" << endl;
    }
    else if(testCase == 4){
        int most_expensive_nat_lib_index = findMostExpensiveNationalLibrary(m, n);
        if(most_expensive_nat_lib_index>=0){
            m[most_expensive_nat_lib_index]->printDetail();
        }else{
            cout << "National Library not found in the array!"<<endl;
        }
        cout << "findMostExpensiveNationalLibrary method OK" << endl;
    }


    for (int i = 0; i < n; ++i) {
        delete m[i];
    }

    delete[] m;

    return 0;
}
