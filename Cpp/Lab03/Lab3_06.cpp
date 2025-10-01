#include <iostream>
#include <string>
using namespace std;

class Animal{
protected:
    string species;
    int legNum;
public:
    Animal(string s, int l){
        species = s;
        legNum = l;
    }
    void setName(string s){
        species = s;
    }
    string getName(){
        return species;
    }
    void setAge(int l){
        legNum = l;
    }
    int getAge(){
        return legNum;
    }
    virtual void Info(){
        cout << "Species: " << species <<endl;
        cout << "LegNumber: " << legNum << endl;
    }

    virtual void sound() = 0;

};
class Dog : public Animal{
private:
    string color;
public:
    Dog(string s, int l, string c) : Animal(s, l){}

    void displayInfo(){
        Info();
        cout<<"yellow";
    }

    void sound() override{
        cout << "gau gau"<<endl;
    }
};
class Chicken : public Animal{
public:
    Chicken(string s, int l) : Animal(s, l){}

    void Info() override{
        cout<< species << " co "<< legNum <<" chan."<<endl;
    }

    void sound() override{
        cout << "o o o"<<endl;
    }
};
main(){
    Dog d("Cho", 4, "vang");
    Chicken c("Ga", 2);

    d.displayInfo();
    c.Info();

    Animal *p;
    p = &d;
    p ->sound();

    p = &c;
    p ->sound();
}
