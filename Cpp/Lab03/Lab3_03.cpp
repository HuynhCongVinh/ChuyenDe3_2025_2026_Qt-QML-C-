#include <iostream>
using namespace std;

class Human{
public:
    string name;
    int age;

    void Info(){
        cout << "Name: " << name << endl;
        cout << "Age: " << age <<endl;
    }
};

class Student : public Human{
public:
    int ID;

    void DisplayInfo(){
        Info();
        cout<<"Ma sinh vien: "<< ID <<endl;
    }
};
main(){
    Student student1;
    student1.name = "Vinh";
    student1.age = 21;
    student1.ID = 001122;
    student1.DisplayInfo();
}