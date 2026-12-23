#include <iostream>
#include <cstring>
using namespace std;

class List
{
private:
    int *broevi;
    int n;
public:
    List()
    {
        broevi = nullptr;
        n = 0;
    }
    List(int *broevi, int n)
    {
        this->n = n;
        this->broevi = new int[n];
        for (int i = 0; i < n; i++)
            this->broevi[i] = broevi[i];
    }
    List(const List &l)
    {
        this->n = l.n;
        broevi = new int[n];
        for (int i = 0; i < n; i++)
            broevi[i] = l.broevi[i];
    }
    List &operator=(const List &l)
    {
        if (this != &l)
        {
            delete [] broevi;
            this->n = l.n;
            broevi = new int[n];
            for (int i = 0; i < n; i++)
                this->broevi[i] = l.broevi[i];
        }
        return *this;
    }
    ~List()
    {
        delete [] broevi;
    }
    int getN() const
    {
        return n;
    }
    int sum() const
    {
        int suma = 0;
        for (int i = 0; i < n; i++)
            suma += broevi[i];
        return suma;
    }
    double average() const
    {
        if (n == 0) return 0;
        return (double)sum() / n;
    }
    void print() const
    {
        cout << n << ": ";
        for (int i = 0; i < n; i++)
            cout << broevi[i] << " ";
        cout << "sum: " << sum();
        cout << " average: " << average() << endl;
    }
};

class ListContainer
{
private:
    List *listi;
    int n;
    int obidi;
public:
    ListContainer()
    {
        listi = nullptr;
        n = 0;
        obidi = 0;
    }
    ListContainer(List *listi, int n)
    {
        this->n = n;
        this->listi = new List[n];
        for (int i = 0; i < n; i++)
            this->listi[i] = listi[i];
        obidi = n;
    }
    ListContainer(const ListContainer &l)
    {
        this->n = l.n;
        this->obidi = l.obidi;
        listi = new List[n];
        for (int i = 0; i < n; i++)
            this->listi[i] = l.listi[i];
    }
    ~ListContainer()
    {
        delete [] listi;
    }
    ListContainer &operator=(const ListContainer &l)
    {
        if (this != &l)
        {
            delete [] listi;
            this->n = l.n;
            this->obidi = l.obidi;
            listi = new List[n];
            for (int i = 0; i < n; i++)
                this->listi[i] = l.listi[i];
        }
        return *this;
    }
    int sum() const
    {
        int suma = 0;
        for (int i = 0; i < n; i++)
            suma += listi[i].sum();
        return suma;
    }
    double average() const
    {
        int suma = 0, broj = 0;
        for (int i = 0; i < n; i++)
        {
            suma += listi[i].sum();
            broj += listi[i].getN();
        }
        if (broj == 0) return 0;
        return (double)suma / broj;
    }
    void addNewList(const List &l)
    {
        obidi++;
        for (int i = 0; i < n; i++)
            if (listi[i].sum() == l.sum())
                return;

        List *tmp = new List[n + 1];
        for (int i = 0; i < n; i++)
            tmp[i] = listi[i];
        tmp[n] = l;
        delete [] listi;
        listi = tmp;
        n++;
    }
    void print() const
    {
        if (n == 0)
        {
            cout << "The list is empty" << endl;
            return;
        }
        for (int i = 0; i < n; i++)
        {
            cout << "List number: " << i + 1 << " List info: ";
            listi[i].print();
        }
        cout << "Sum: " << sum() << " Average: " << average() << endl;
        cout << "Successful attempts: " << n
             << " Failed attempts: " << obidi - n << endl;
    }
};

int main()
{
    ListContainer lc;
    int N;
    cin >> N;

    for (int i = 0; i < N; i++)
    {
        int n;
        int niza[100];
        cin >> n;
        for (int j = 0; j < n; j++)
            cin >> niza[j];

        List l = List(niza, n);
        lc.addNewList(l);
    }

    int testCase;
    cin >> testCase;

    if (testCase == 1)
    {
        cout << "Test case for operator =" << endl;
        ListContainer lc1;
        lc1.print();
        cout << lc1.sum() << " " << lc.sum() << endl;
        lc1 = lc;
        lc1.print();
        cout << lc1.sum() << " " << lc.sum() << endl;
        lc1.sum();
        lc1.average();
    }
    else
    {
        lc.print();
    }
}
