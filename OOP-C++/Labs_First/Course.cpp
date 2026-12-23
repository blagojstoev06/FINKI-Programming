#include <iostream>
#include <cstring>
using namespace std;
class Course
{
protected:
    char name[100];
    char tutor[100];
    char oblast[50];
    int casovi;
    int cena;
public:
    Course()
    {
        strcpy(name,"");
        strcpy(tutor,"");
        strcpy(oblast,"");
        casovi=0;
        cena=0;
    }
    Course(char *name, char *tutor, char *oblast, int casovi, int cena)
    {
        strcpy(this->name,name);
        strcpy(this->tutor,tutor);
        strcpy(this->oblast,oblast);
        this->casovi=casovi;
        this->cena=cena;
    }
    Course(const Course &c)
    {
        strcpy(this->name,c.name);
        strcpy(this->tutor,c.tutor);
        strcpy(this->oblast,c.oblast);
        this->casovi=c.casovi;
        this->cena=c.cena;
    }
    int getHours()
    {
        return casovi;
    }
    int getPrice()
    {
        return cena;
    }
    char *getCourseName()
    {
        return name;
    }
    char *getLecturer()
    {
        return tutor;
    }
    char *getField()
    {
        return oblast;
    }
};
class TrainingCenter
{
private:
    char namecenter[50];
    int n;
    Course courses[100];
public:
    TrainingCenter()
    {
        strcpy(namecenter,"");
        n=0;
    }
    TrainingCenter(char *namecenter, int n, Course *courses)
    {
        strcpy(this->namecenter,namecenter);
        this->n=n;
        for (int i=0; i<n; i++)
        {
            this->courses[i]=courses[i];
        }
    }
    Course cheapestCourse()
    {
        int index=0;
        for (int i=0; i<n; i++)
        {
            if (courses[i].getPrice()<courses[index].getPrice())
            {
                index=i;
            }
            else if (courses[i].getPrice()==courses[index].getPrice() && courses[i].getHours()>courses[index].getHours())
            {
                index=i;
            }
        }
            return courses[index];
    }
};

int main() {
    char centerName[50];
    int n;
    cin >> centerName >> n;

    Course courses[100];

    for (int i = 0; i < n; i++) {
        char courseName[100], lecturer[100], field[50];
        int hours, price;
        cin >> courseName >> lecturer >> field >> hours >> price;

        Course c(courseName, lecturer, field, hours, price);
        courses[i] = Course(c);
    }

    TrainingCenter center(centerName, n, courses);
    Course cheapest = center.cheapestCourse();

    cout << "The selected course is: "
         << cheapest.getCourseName() << " taught by "
         << cheapest.getLecturer() << " in field "
         << cheapest.getField() << ", duration "
         << cheapest.getHours() << " hours, price "
         << cheapest.getPrice() << ".";

    return 0;
}
