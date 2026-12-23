#include <iostream>
#include <cstring>
using namespace std;
class Camera
{
protected:
    char model[21];
    int mpx;
    int godina;
public:
    Camera()
    {
        strcpy(model,"");
        mpx=0;
        godina=0;
    }
    Camera(char *model, int mpx, int godina)
    {
        strcpy(this->model,model);
        this->mpx=mpx;
        this->godina=godina;
    }
    Camera(const Camera &c)
    {
        strcpy(this->model,c.model);
        this->mpx=c.mpx;
        this->godina=c.godina;
    }
    ~Camera(){};
    char *getModel()
    {
        return model;
    }
    int getMx()
    {
        return mpx;
    }
    int getGodina()
    {
        return godina;
    }
   virtual void print()
    {
        cout<<model<<" "<<mpx<<"MP, produced in: "<<godina<<endl;
    }
};
class Photographer
{
private:
    char name[20];
    char prezime[20];
    Camera camera;
public:
    Photographer()
    {
        strcpy(name,"");
        strcpy(prezime,"");
    }
    Photographer(char *name, char *prezime, Camera camera)
    {
        strcpy(this->name,name);
        strcpy(this->prezime,prezime);
        this->camera=camera;
    }
    ~Photographer(){};
    char *getName()
    {
        return name;
    }
    char *getSurname()
    {
        return prezime;
    }
    Camera getCamera()
    {
        return camera;
    }
    void print()
    {
        cout<<name<<" "<<prezime<<" shoots with the camera: ";
        camera.print();
    }
};
//DO NOT CHANGE THE MAIN FUNCTION
int main() {
    char model[20];
    int megapixels;
    int year;
    char name[20];
    char surname[20];

    int testCase;

    cin >> testCase;

    cin >> model;
    cin >> megapixels;
    cin >> year;
    cin >> name;
    cin >> surname;

    if(testCase == 1){
        Camera camera(model, megapixels, year);

        Photographer photographer(name, surname, camera);
        photographer.print();
    }

    if(testCase == 2){
        Camera camera(Camera(model, megapixels, year));

        Photographer photographer(name, surname, camera);
        photographer.print();
    }
}
