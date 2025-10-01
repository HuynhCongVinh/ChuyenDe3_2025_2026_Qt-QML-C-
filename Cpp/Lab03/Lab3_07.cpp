#include <iostream>
using namespace std;

class Base{
private:
    int privateVar = 1;
protected:
    int protectedVar = 2;
public:
    int publicVar = 3;

    void showDataFromBase(){
        cout << "Truy cap tu lop co so";
        cout << "privateVar = "<<privateVar<<endl;
        cout << "protectedVar = "<<protectedVar<<endl;
        cout << "publicVar = "<<publicVar<<endl;
    }
};

class BaseSon : Base{
public:
    void showDataFromBaseSon(){
        cout << "Truy cap tu lop con";
        // cout << "privateVar = "<<privateVar<<endl;
        cout << "protectedVar = "<<protectedVar<<endl;
        cout << "publicVar = "<<publicVar<<endl;
    }
};

main(){
    Base b;
    b.showDataFromBase();

    BaseSon s;
    s.showDataFromBaseSon();

    cout<<"Truy cap ben ngoai lop";
    // cout << "privateVar = "<<privateVar<<endl;
    // cout << "protectedVar = "<<protectedVar<<endl;
    cout << "publicVar = "<<b.publicVar<<endl;

    return 0;
}