#include <iostream>
#include <cstring>
using namespace std;
class StockRecord
{
private:
    char id[13];
    char name[50];
    double cena;
    double momentalnacena;
    int brojakcii;
public:
    StockRecord()
    {
        strcpy(id,"");
        strcpy(name,"");
        cena=0;
        momentalnacena=0;
        brojakcii=0;
    }
    StockRecord(char *id, char *name, float cena, int brojakcii)
    {
        strcpy(this->id,id);
        strcpy(this->name,name);
        this->cena=cena;
        this->momentalnacena=momentalnacena;
        this->brojakcii=brojakcii;
    }
    StockRecord(const StockRecord &s)
    {
        strcpy(this->id,s.id);
        strcpy(this->name,s.name);
        this->cena=s.cena;
        this->momentalnacena=s.momentalnacena;
        this->brojakcii=s.brojakcii;

    }
    void setNewPrice(double c)
    {
        momentalnacena=c;
    }
    double value()
    {
        return brojakcii*momentalnacena;
    }
    double profit()
    {
        return brojakcii*(momentalnacena-cena);
    }
    friend ostream& operator<<(ostream& out, StockRecord &s)
    {
        out<<s.name<<" "<<s.brojakcii<<" "<<s.cena<<" "<<s.momentalnacena<<" "<<s.profit()<<endl;
        return out;
    }
};
class Client
{
private:
    char namesurname[60];
    int id;
    StockRecord *stock_record;
    int n;
public:
    Client()
    {
        strcpy(namesurname,"");
        id=0;
        stock_record=nullptr;
        n=0;
    }
    Client(char* namesurname, int id)
    {
        strcpy(this->namesurname,namesurname);
        this->id=id;
        stock_record=nullptr;
        n=0;
    }
    Client(char *namesurname, int id, StockRecord *stock_record, int n)
    {
        strcpy(this->namesurname,namesurname);
        this->id=id;
        this->n=n;
        this->stock_record=new StockRecord[n];
        for (int i=0; i<n; i++)
        {
            this->stock_record[i]=stock_record[i];
        }
    }
    Client(const Client &c)
    {
        strcpy(this->namesurname,c.namesurname);
        this->id=c.id;
        this->n=c.n;
        this->stock_record=new StockRecord[n];
        for (int i=0; i<n; i++)
        {
            this->stock_record[i]=c.stock_record[i];
        }
    }
    Client &operator=(const Client &c)
    {
        if (this!=&c)
        {
            delete [] stock_record;
            strcpy(this->namesurname,c.namesurname);
            this->id=c.id;
            this->n=c.n;
            this->stock_record=new StockRecord[n];
            for (int i=0; i<n; i++)
            {
                this->stock_record[i]=c.stock_record[i];
            }
        }
        return *this;
    }
    ~Client()
    {
        delete [] stock_record;
    }
    double totalValue()
    {
        double sum=0;
        for (int i=0; i<n; i++)
        {
            sum+=stock_record[i].value();
        }
        return sum;
    }
    Client &operator+=(StockRecord s)
    {
        StockRecord *tmp=new StockRecord[n+1];
        for (int i=0; i<n; i++)
        {
            tmp[i]=stock_record[i];
        }
        tmp[n]=s;
        delete [] stock_record;
        stock_record=tmp;
        n++;
        return *this;
    }
    friend ostream& operator<<(ostream &out, Client &c)
    {
        out<<c.id<<" "<<c.totalValue()<<endl;
        for (int i=0; i<c.n; i++)
        {
            out<<c.stock_record[i];
        }
        return out;
    }
};
int main()
{
    int test;
    cin >> test;

    if(test == 1){
        double price;
        cout << "=====TEST NA KLASATA StockRecord=====" << endl;
        StockRecord sr("1", "Microsoft", 60.0, 100);
        cout << "Konstruktor OK" << endl;
        cin >> price;
        sr.setNewPrice(price);
        cout << "SET metoda OK" << endl;
    }
    else if(test == 2){
        cout << "=====TEST NA METODITE I OPERATOR << OD KLASATA StockRecord=====" << endl;
        char id[12], company[50];
        double price, newPrice;
        int n, shares;
        cin >> n;
        for(int i = 0; i < n; ++i){
            cin >> id;
            cin >> company;
            cin >> price;
            cin >> newPrice;
            cin >> shares;
            StockRecord sr(id, company, price, shares);
            sr.setNewPrice(newPrice);
            cout << sr.value() << endl;
            cout << sr;
        }
    }
    else if(test == 3){
        cout << "=====TEST NA KLASATA Client=====" << endl;
        char companyID[12], companyName[50], clientName[50];
        int clientID, n, shares;
        double oldPrice, newPrice;
        bool flag = true;
        cin >> clientName;
        cin >> clientID;
        cin >> n;
        Client c(clientName, clientID);
        cout << "Konstruktor OK" << endl;
        for(int i = 0; i < n; ++i){
            cin >> companyID;
            cin >> companyName;
            cin >> oldPrice;
            cin >> newPrice;
            cin >> shares;
            StockRecord sr(companyID, companyName, oldPrice, shares);
            sr.setNewPrice(newPrice);
            c += sr;
            if(flag){
                cout << "Operator += OK" << endl;
                flag = false;
            }
        }
        cout << c;
        cout << "Operator << OK" << endl;
    }
    return 0;
}
