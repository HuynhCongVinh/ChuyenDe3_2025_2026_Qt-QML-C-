#include <iostream>
using namespace std;

class Animal{
public:
    virtual void sound(){
        cout << "Tieng keu cua dong vat";
    }
};

class Dog : public Animal{
public:
    void sound(){
        cout << "gau gau"<<endl;
    }
};
class Cat : public Animal{
public:
    void sound(){
        cout << "meow meow"<<endl;
    }
};
main(){
    Animal *a;
    Dog d;
    Cat c;

    a = &d;
    a->sound();

    a = &c;
    a->sound();
}