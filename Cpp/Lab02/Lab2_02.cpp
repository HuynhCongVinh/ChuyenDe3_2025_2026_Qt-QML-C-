#include <iostream>
using namespace std;

struct A {
    int a;     // 4 bytes
    char b;    // 1 byte
    double c;  // 8 bytes
};

struct B {
    char b;    // 1 byte
    int a;     // 4 bytes
    double c;  // 8 bytes
};

struct C {
    double c;  // 8 bytes
    int a;     // 4 bytes
    char b;    // 1 byte
};

int main() {
    cout << "Size of struct A: " << sizeof(A) << " bytes" << endl;
    cout << "Size of struct B: " << sizeof(B) << " bytes" << endl;
    cout << "Size of struct C: " << sizeof(C) << " bytes" << endl;

    return 0;
}
