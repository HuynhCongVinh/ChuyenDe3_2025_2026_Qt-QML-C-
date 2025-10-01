#include <iostream>
using namespace std;

class Animal{
public:
    virtual void sound() = 0;
    void run(){
        cout << "Tat ca dong vat deu chay" <<endl;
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
    Dog d;
    Cat c;
    d.sound();
    d.run();
    c.sound();
    c.run();
}