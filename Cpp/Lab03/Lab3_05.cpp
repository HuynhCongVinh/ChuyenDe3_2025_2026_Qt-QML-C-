#include <iostream>
#include <string>
using namespace std;

class Human{
private:
    string name;
    int age;
public:
    Human(string name1, int age1){
        name = name1;
        age = age1;
    }
    void setName(string nameB){
        name = nameB;
    }
    string getName(){
        return name;
    }
    void setAge(int ageB){
        age = ageB;
    }
    int getAge(){
        return age;
    }
    void Info(){
        cout << "Name: " << name <<endl;
        cout << "Age: " << age << endl;
    }
};
main(){
    Human human1("Cong Vinh", 21);
    human1.Info();

    human1.setAge(23);
    cout << "Sau khi cap nhat";
    human1.Info();
}
