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
main(){
    Human Human1;
    Human1.name = "Vinh";
    Human1.age = 21;

    Human1.Info();

    Human Human2;
    Human2.name = "Huy";
    Human2.age = 22;

    Human2.Info();
}