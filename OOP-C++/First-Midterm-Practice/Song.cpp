#include <iostream>
#include <cstring>
using namespace std;
enum tip {
    pop,
    rap,
    rock
};

class Pesna {
protected:
    char *name;
    int vreme;
    tip t;

public:
    Pesna() {
        name = nullptr;
        vreme = 0;
        t = pop;
    }

    Pesna(char *name, int vreme, tip t) {
        this->name = new char[strlen(name) + 1];
        strcpy(this->name, name);

        this->vreme = vreme;
        this->t = t;
    }


    Pesna(const Pesna &p) {
        name = new char[strlen(p.name) + 1];
        strcpy(name, p.name);

        vreme = p.vreme;
        t = p.t;
    }


    Pesna &operator=(const Pesna &p) {
        if (this != &p) {
            delete[] name;

            name = new char[strlen(p.name) + 1];
            strcpy(name, p.name);

            vreme = p.vreme;
            t = p.t;
        }
        return *this;
    }

    ~Pesna() {
        delete[] name;
    }

    int getVreme() {
        return vreme;
    }

    tip getTip() {
        return t;
    }

    void pecati() {
        cout << "\"" << name << "\"-" << vreme << "min"<<endl;
    }
};

class CD {
private:
    Pesna pesni[10];
    int n;
    int maxvreme;

public:

    CD() {
        n = 0;
        maxvreme = 0;
    }

    CD(int maxvreme) {
        n = 0;
        this->maxvreme = maxvreme;
    }


    CD(Pesna *pesni, int n, int maxvreme) {
        this->n = 0;
        this->maxvreme = maxvreme;

        for (int i = 0; i < n && i < 10; i++) {
            if (vkupnoVreme() + pesni[i].getVreme() <= maxvreme) {
                this->pesni[this->n++] = pesni[i];
            }
        }
    }

    int vkupnoVreme() {
        int sum = 0;

        for (int i = 0; i < n; i++) {
            sum += pesni[i].getVreme();
        }

        return sum;
    }

    void dodadiPesna(Pesna p) {
        if (n < 10 &&
            vkupnoVreme() + p.getVreme() <= maxvreme) {
            pesni[n++] = p;
        }
    }

    void pecatiPesniPoTip(tip t) {
        for (int i = 0; i < n; i++) {
            if (pesni[i].getTip() == t) {
                pesni[i].pecati();
            }
        }
    }

    int getBroj() {
        return n;
    }

    Pesna getPesna(int i) {
        return pesni[i];
    }
};
int main() {
	// se testira zadacata modularno
    int testCase;
    cin >> testCase;

	int n, minuti, kojtip;
	char ime[50];

	if(testCase == 1) {
        cout << "===== Testiranje na klasata Pesna ======" << endl;
        cin >> ime;
        cin >> minuti;
        cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
        Pesna p(ime,minuti,(tip)kojtip);
		p.pecati();
    } else if(testCase == 2) {
        cout << "===== Testiranje na klasata CD ======" << endl;
		CD omileno(20);
		cin>>n;
			for (int i=0;i<n;i++){
				cin >> ime;
				cin >> minuti;
				cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
				Pesna p(ime,minuti,(tip)kojtip);
				omileno.dodadiPesna(p);
			}
        	for (int i=0; i<n; i++)
				(omileno.getPesna(i)).pecati();
	}
    else if(testCase == 3) {
        cout << "===== Testiranje na metodot dodadiPesna() od klasata CD ======" << endl;
		CD omileno(20);
		cin>>n;
			for (int i=0;i<n;i++){
				cin >> ime;
				cin >> minuti;
				cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
				Pesna p(ime,minuti,(tip)kojtip);
				omileno.dodadiPesna(p);
			}
        	for (int i=0; i<omileno.getBroj(); i++)
				(omileno.getPesna(i)).pecati();
    }
    else if(testCase == 4) {
        cout << "===== Testiranje na metodot pecatiPesniPoTip() od klasata CD ======" << endl;
		CD omileno(20);
		cin>>n;
			for (int i=0;i<n;i++){
				cin >> ime;
				cin >> minuti;
				cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
				Pesna p(ime,minuti,(tip)kojtip);
				omileno.dodadiPesna(p);
			}
        cin>>kojtip;
        omileno.pecatiPesniPoTip((tip)kojtip);

    }
    else if(testCase == 5) {
        cout << "===== Testiranje na metodot pecatiPesniPoTip() od klasata CD ======" << endl;
		CD omileno(20);
		cin>>n;
			for (int i=0;i<n;i++){
				cin >> ime;
				cin >> minuti;
				cin >> kojtip; //se vnesuva 0 za POP,1 za RAP i 2 za ROK
				Pesna p(ime,minuti,(tip)kojtip);
				omileno.dodadiPesna(p);
			}
        cin>>kojtip;
        omileno.pecatiPesniPoTip((tip)kojtip);

    }

return 0;
}
