#include <iostream>
#include <iomanip>
#include <cstring>
using namespace std;
class Passenger;
class Ticket
{
protected:
char routeCode[100];
    int price;
    static int totalSoldTickets;
public:
    Ticket()
    {
        strcpy(routeCode,"");
        price=0;
    }
    Ticket(char *routeCode, int price)
    {
        strcpy(this->routeCode,routeCode);
        this->price=price;
    }
    Ticket(const Ticket &t)
    {
        strcpy(this->routeCode,t.routeCode);
        this->price=t.price;
    }
    void print()
    {
        cout<<routeCode<<" "<<price<<" ";
    }
    static void registerSale()
    {
        totalSoldTickets++;
    }
    friend void showRouteStatistics(Passenger passengers[], int n, Ticket tickets[], int m);
};
int Ticket::totalSoldTickets=0;
class Passenger
{
private:
    char name[100];
    Ticket tickets[50];
    int n;
public:
    Passenger()
    {
        strcpy(name,"");
        n=0;
    }
    Passenger(char *name)
    {
        strcpy(this->name,name);
        n=0;
    }
    Passenger(char *name, Ticket *tickets, int n)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->tickets[i]=tickets[i];
        }
    }
    void print()
    {
        cout<<name<<endl;
        for (int i=0; i<n; i++)
        {
            tickets[i].print();
        }
        cout<<endl;
    }
    void addTicket(const Ticket& ticket)
    {
        tickets[n]=ticket;
        n++;
        Ticket::registerSale();
    }
    friend  void showRouteStatistics(Passenger passengers[], int n, Ticket tickets[], int m);
};
void showRouteStatistics(Passenger passengers[], int n, Ticket tickets[], int m)
{
    cout << fixed << setprecision(2);
    for (int i=0; i<m; i++)
    {
        int counter=0;
        for (int j=0; j<n; j++)
        {
            for (int k=0; k<passengers[j].n; k++)
            {
                if (strcmp(tickets[i].routeCode,passengers[j].tickets[k].routeCode)==0)
                {
                    counter++;
                    break;
                }
            }
        }
        double percent=0;
        if (n>0)
        {
            percent=100.0*counter/n;
        }
        tickets[i].print();
        cout << percent << "%" << endl;
    }
    double average=0;
    if (n>0 && m>0)
    {
        average=100.0*Ticket::totalSoldTickets/(n*m);
    }
    cout << "Average ticket coverage: "
         << average << "%" << endl;
}
int main(){

    int n;
    cin >> n;
    cin.ignore();

    Passenger passengers[100];

    for(int i=0;i<n;i++){

        char pname[50];
        cin.getline(pname,50);
        passengers[i] = Passenger(pname);

        int k;
        cin >> k;
        cin.ignore();

        for(int j=0;j<k;j++){

            char rc[30];
            int price;

            cin.getline(rc,30);
            cin >> price;
            cin.ignore();

            Ticket t(rc,price);
            passengers[i].addTicket(t);
        }
    }

    int m;
    cin >> m;
    cin.ignore();

    Ticket allTickets[100];

    for(int i=0;i<m;i++){
        char rc[30];
        int price;
        cin.getline(rc,30);
        cin >> price;
        cin.ignore();
        allTickets[i] = Ticket(rc,price);
    }

    showRouteStatistics(passengers,n,allTickets,m);

    return 0;
}