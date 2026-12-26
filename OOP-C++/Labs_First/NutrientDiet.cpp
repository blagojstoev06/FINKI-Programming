#include <iostream>
#include <cstring>
using namespace std;
class NutrientDiet
{
protected:
    int calories;
    int protein;
    int fat;
    int carbohydrates;
public:
    NutrientDiet()
    {
        calories=0;
        protein=0;
        fat=0;
        carbohydrates=0;
    }
    NutrientDiet(int calories, int protein, int fat, int carbohydrates)
    {
        this->calories=calories;
        this->protein=protein;
        this->fat=fat;
        this->carbohydrates=carbohydrates;
    }
    NutrientDiet (const NutrientDiet &n)
    {
        this->calories=n.calories;
        this->protein=n.protein;
        this->fat=n.fat;
        this->carbohydrates=n.carbohydrates;
    }
    double calculateScore()
    {
        return protein*2+carbohydrates-fat*1.5-calories/100.0;
    }
    virtual void print()
    {
        cout<<"Nutrient diet: "<<endl;
        cout<<calories<<" calories"<<endl;
        cout<<protein<<" protein"<<endl;
        cout<<fat<<" fat"<<endl;
        cout<<carbohydrates<<" carbohydrates"<<endl;
    }
};
class ProteinDiet:public NutrientDiet
{
private:
    int extraProtein;
public:
    ProteinDiet()
    {
        extraProtein=0;
    }
    ProteinDiet(int calories, int protein, int fat, int carbohydrates,int extraProtein):NutrientDiet(calories,protein,fat,carbohydrates)
    {
        this->extraProtein=extraProtein;
    }
    ProteinDiet(const ProteinDiet &p)
    {
        this->extraProtein=extraProtein;
    }
    double calculateScore()
    {
        return NutrientDiet::calculateScore()+extraProtein;
    }
    void print()
    {
        if (extraProtein<0)
        {
            cout<<"Lack of protein"<<endl;
        }
        else if (extraProtein>0)
        {

        cout<<"Protein diet: "<<endl;
        cout<<NutrientDiet::calories<<" calories"<<endl;
        cout<<NutrientDiet::protein<<" protein"<<endl;
        cout<<NutrientDiet::fat<<" fat"<<endl;
        cout<<NutrientDiet::carbohydrates<< " carbohydrates"<<endl;
        }
        else if (extraProtein==0)
        {
            NutrientDiet::print();
        }
    }
};
int main() {
    int n;
    int calories, protein, fat, carbs, extraProtein;

    NutrientDiet *diets;
    ProteinDiet *proteinDiets;

    cin >> n;

    diets = new NutrientDiet[n];
    proteinDiets = new ProteinDiet[n];

    for (int i = 0; i < n; i++) {
        cin >> calories >> protein >> fat >> carbs;
        diets[i] = NutrientDiet(calories, protein, fat, carbs);
    }

    for (int i = 0; i < n; i++) {
        cin >> calories >> protein >> fat >> carbs >> extraProtein;
        proteinDiets[i] = ProteinDiet(calories, protein, fat, carbs, extraProtein);
    }

    int testCase;
    cin >> testCase;

    if (testCase == 1) {
        cout << "===Testiranje na klasata NutrientDiet===" << endl;
        for (int i = 0; i < n; i++) {
            diets[i].print();
            cout << "Score: " << diets[i].calculateScore() << endl;
        }
    } else {
        cout << "===Testiranje na klasata ProteinDiet===" << endl;
        for (int i = 0; i < n; i++) {
            proteinDiets[i].print();
            cout << "Score: " << proteinDiets[i].calculateScore() << endl;
        }
    }

    delete[] diets;
    delete[] proteinDiets;

    return 0;
}