#include <iostream>
#include <cstring>
using namespace std;
class Animal
{
private:
    char name[100];
    char vid[50];
    char kontinent[50];
    int vozrast;
    int tezina;
public:
    int getAge()
    {
        return vozrast;
    }
    int getWeight()
    {
        return tezina;
    }
    char *getName()
    {
        return name;
    }
    char *getSpecies()
    {
        return vid;
    }
    char *getContinent()
    {
        return kontinent;
    }
    Animal()
    {
        strcpy(name,"");
        strcpy(vid,"");
        strcpy(kontinent,"");
        vozrast=0;
        tezina=0;
    }
    Animal(char *name, char *vid, char *kontinent, int vozrast, int tezina)
    {
        strcpy(this->name,name);
        strcpy(this->vid,vid);
        strcpy(this->kontinent,kontinent);
        this->vozrast=vozrast;
        this->tezina=tezina;
    }
    Animal(const Animal &a)
    {
        strcpy(this->name,a.name);
        strcpy(this->vid,a.vid);
        strcpy(this->kontinent,a.kontinent);
        this->vozrast=a.vozrast;
        this->tezina=a.tezina;
    }

};
class Zoo
{
private:
    char name[50];
    int n;
    Animal animals[100];
public:
    Zoo()
    {
        strcpy(name,"");
        n=0;
    }
    Zoo(char *name, int n, Animal *animals)
    {
        strcpy(this->name,name);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->animals[i]=animals[i];
        }
    }
    Animal oldestAnimal()
    {
        int index=-1;
        for (int i=0; i<n; i++)
        {
            if (animals[i].getAge()>animals[index].getAge())
            {
                index=i;
            }
            else if (animals[i].getAge()==animals[index].getAge() && animals[i].getWeight()>animals[index].getWeight())
            {
                index=i;
            }
        }
        return animals[index];
    }
};
int main() {
    char zooName[50];
    int n;
    cin >> zooName >> n;

    Animal animals[100];

    for (int i = 0; i < n; i++) {
        char name[100], species[50], continent[50];
        int age, weight;
        cin >> name >> species >> continent >> age >> weight;

        Animal a(name, species, continent, age, weight);
        animals[i] = Animal(a);
    }

    Zoo zoo(zooName, n, animals);
    Animal oldest = zoo.oldestAnimal();

    cout << "The selected animal is: "
         << oldest.getName() << " of species "
         << oldest.getSpecies() << " from "
         << oldest.getContinent() << ", age "
         << oldest.getAge() << ", weight "
         << oldest.getWeight() << ".";

    return 0;
}