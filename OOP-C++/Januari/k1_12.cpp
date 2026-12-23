#include <iostream>
#include <cstring>
using namespace std;
class Zichara
{
private:
    char *mesto;
    int cena;
public:
    Zichara()
    {
        mesto=nullptr;
        cena=0;
    }
    Zichara(char *mesto, int cena)
    {
        this->mesto=new char[strlen(mesto)+1];
        strcpy(this->mesto,mesto);
        this->cena=cena;
    }
    Zichara(const Zichara &z)
    {
        this->mesto=new char[strlen(z.mesto)+1];
        strcpy(this->mesto,z.mesto);
        this->cena=z.cena;
    }
    Zichara &operator=(const Zichara &z)
    {
        if (this!=&z)
        {
            delete [] mesto;
            this->mesto=new char[strlen(z.mesto)+1];
            strcpy(this->mesto,z.mesto);
            this->cena=z.cena;
        }
        return *this;
    }
    ~Zichara()
    {
        delete [] mesto;
    }
    char *getMesto()
    {
        return mesto;
    }
    int getCena()
    {
        return cena;
    }
};
class PlaninarskiDom
{
private:
    char imep[15];
    int cena[2];
    char klasa;
    bool zicara;
    Zichara *zichara;
public:
    PlaninarskiDom()
    {
        strcpy(imep,"");
        cena[0]=cena[1]=0;
        klasa='F';
        zicara=false;
        zichara=nullptr;
    }
    PlaninarskiDom(char *imep, int *cena, char klasa, bool zicara, Zichara *zichara)
    {
        strcpy(this->imep,imep);
        this->cena[0]=cena[0];
        this->cena[1]=cena[1];
        this->klasa=klasa;
        this->zicara=zicara;

        if (zichara!=nullptr)
        {
            this->zichara=new Zichara(*zichara);
        }
        else
        {
            this->zichara=nullptr;
        }
    }
    ~PlaninarskiDom()
    {
        delete  zichara;
    }
    PlaninarskiDom(const PlaninarskiDom &p)
    {

        strcpy(this->imep,p.imep);
        this->cena[0]=p.cena[0];
        this->cena[1]=p.cena[1];
        this->klasa=p.klasa;
        this->zicara=p.zicara;
        if (p.zichara!=nullptr)
        {
            this->zichara=new Zichara(*p.zichara);
        }
        else
        {
            this->zichara=nullptr;
        }
    }
    PlaninarskiDom &operator=(const PlaninarskiDom &p)
    {
        if (this!=&p)
        {
            delete  zichara;

            strcpy(this->imep,p.imep);
            this->cena[0]=p.cena[0];
            this->cena[1]=p.cena[1];
            this->klasa=p.klasa;
            this->zicara=p.zicara;
            this->zichara=new Zichara(*p.zichara);
        }
        return *this;
    }
    PlaninarskiDom &operator--()
    {
        if (klasa<'F')
        {
            klasa++;
        }
        return *this;
    }
    friend ostream &operator<<(ostream &out, PlaninarskiDom &p)
    {
        out<<p.imep<<" klasa:"<<p.klasa;
        if (p.zicara)
        {
            out<<" so Zichara"<<endl;
        }
        out<<endl;
        return out;

    }
    bool operator<=(char znak)
    {
        return klasa<=znak;
    }
void  presmetajDnevenPrestoj(int den, int mesec, int &cenaPrestoj)
    {
        if (den<1 || den>31 || mesec<1 || mesec>12 )
        {
            return;
        }
        if (mesec>=4 && mesec<=8)
        {
            cenaPrestoj=cena[0];
        }
        else
        {
            cenaPrestoj=cena[1];
        }
        if (zicara && zichara!=nullptr)
        {
            cenaPrestoj+=zichara->getCena();
        }
    }
    PlaninarskiDom(char *imep,int *cena, char klasa)
    {
        strcpy(this->imep,imep);
        this->cena[0]=cena[0];
        this->cena[1]=cena[1];
        this->klasa=klasa;
        zichara=nullptr;
        zicara=false;
    }
    void setZichara(Zichara z)
    {
        delete zichara;
        zichara=new Zichara(z);
        zicara=true;
    }
};

int main(){

    PlaninarskiDom p; //креирање на нов објект од класата планинарски дом

    //во следниот дел се вчитуваат информации за планинарскиот дом
    char imePlaninarskiDom[15],mestoZichara[30],klasa;
    int ceni[12];
    int dnevnakartaZichara;
    bool daliZichara;
    cin>>imePlaninarskiDom;
    for (int i=0;i<2;i++) cin>>ceni[i];
    cin>>klasa;
    cin>>daliZichara;

    //во следниот дел се внесуваат информации и за жичарата ако постои
    if (daliZichara) {
        cin>>mestoZichara>>dnevnakartaZichara;
        PlaninarskiDom pom(imePlaninarskiDom,ceni,klasa);
        Zichara r(mestoZichara,dnevnakartaZichara);
        pom.setZichara(r);
        p=pom;
    }
    else{
        PlaninarskiDom *pok=new PlaninarskiDom(imePlaninarskiDom,ceni,klasa);
        p=*pok;
    }

    //се намалува класата на планинарскиот дом за 2
    --p;
    --p;

    int cena;
    int den,mesec;
    cin>>den>>mesec;
    try{
        p.presmetajDnevenPrestoj(den,mesec,cena); //тука се користи функцијата presmetajDnevenPrestoj
        cout<<"Informacii za PlaninarskiDomot:"<<endl;
        cout<<p;
        if (p<='D')
            cout<<"Planinarskiot dom za koj se vneseni informaciite ima klasa poniska ili ista so D\n";

        cout<<"Cenata za "<<den<<"."<<mesec<<" e "<<cena; //се печати цената за дадениот ден и месец
    }
    catch (int){
        cout<<"Mesecot ili denot e greshno vnesen!";
    }
}
