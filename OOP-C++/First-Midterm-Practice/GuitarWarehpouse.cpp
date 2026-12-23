#include <iostream>
#include <cstring>
using namespace std;

class Gitara {
private:
    char seriskibroj[25];
    double nabavna;
    int proizvodstvo;
    char tip[40];

public:
    Gitara() {
        strcpy(seriskibroj, "");
        nabavna = 0;
        proizvodstvo = 0;
        strcpy(tip, "");
    }

    Gitara(const char *tip, const char *seriski, int proizvodstvo, double nabavna) {
        strcpy(this->seriskibroj, seriski);
        this->nabavna = nabavna;
        this->proizvodstvo = proizvodstvo;
        strcpy(this->tip, tip);
    }

    char *getSeriski() {
        return seriskibroj;
    }

    double getNabavna() {
        return nabavna;
    }

    int getGodina() {
        return proizvodstvo;
    }

    char *getTip() {
        return tip;
    }

    bool daliIsti(Gitara g) {
        return strcmp(seriskibroj, g.getSeriski()) == 0;
    }

    void pecati() {
        cout << seriskibroj << " " << tip << " " << nabavna << endl;
    }
};

class Magacin {
private:
    char name[30];
    char lokacija[60];
    Gitara *gitari;
    int n;
    int godotvaranje;

public:
    Magacin() {
        strcpy(name, "");
        strcpy(lokacija, "");
        gitari = nullptr;
        n = 0;
        godotvaranje = 0;
    }

    Magacin(const char *name, const char *lokacija) {
        strcpy(this->name, name);
        strcpy(this->lokacija, lokacija);
        n = 0;
        gitari = nullptr;
        godotvaranje = 0;
    }

    Magacin(const char *name, const char *lokacija, int godina) {
        strcpy(this->name, name);
        strcpy(this->lokacija, lokacija);
        n = 0;
        gitari = nullptr;
        this->godotvaranje = godina;
    }

    Magacin(const char *name, const char *lokacija, Gitara *gitari, int n, int godotvaranje) {
        strcpy(this->name, name);
        strcpy(this->lokacija, lokacija);
        this->n = n;
        this->godotvaranje = godotvaranje;
        this->gitari = new Gitara[n];
        for (int i = 0; i < n; i++) {
            this->gitari[i] = gitari[i];
        }
    }

    Magacin(const Magacin &m) {
        strcpy(name, m.name);
        strcpy(lokacija, m.lokacija);
        n = m.n;
        godotvaranje = m.godotvaranje;
        gitari = new Gitara[n];
        for (int i = 0; i < n; i++) {
            gitari[i] = m.gitari[i];
        }
    }

    double vrednost() {
        double suma = 0;
        for (int i = 0; i < n; i++) {
            suma += gitari[i].getNabavna();
        }
        return suma;
    }

    void dodadi(Gitara d) {
        Gitara *tmp = new Gitara[n + 1];
        for (int i = 0; i < n; i++) {
            tmp[i] = gitari[i];
        }
        tmp[n] = d;
        delete[] gitari;
        gitari = tmp;
        n++;
    }

    ~Magacin() {
        delete[] gitari;
    }

    void prodadi(Gitara p) {
        int novBroj = 0;
        for (int i = 0; i < n; i++) {
            if (!gitari[i].daliIsti(p)) {
                novBroj++;
            }
        }
        Gitara *tmp = new Gitara[novBroj];
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (!gitari[i].daliIsti(p)) {
                tmp[j] = gitari[i];
                j++;
            }
        }
        delete[] gitari;
        gitari = tmp;
        n = novBroj;
    }

    void pecati(bool daliNovi) {
        cout << name << " " << lokacija << endl;
        for (int i = 0; i < n; i++) {
            if (!daliNovi || gitari[i].getGodina() > godotvaranje) {
                gitari[i].pecati();
            }
        }
    }

    Magacin& operator=(const Magacin &m) {
        if (this != &m) {
            delete[] gitari;
            strcpy(name, m.name);
            strcpy(lokacija, m.lokacija);
            n = m.n;
            godotvaranje = m.godotvaranje;
            gitari = new Gitara[n];
            for (int i = 0; i < n; i++) {
                gitari[i] = m.gitari[i];
            }
        }
        return *this;
    }
};
