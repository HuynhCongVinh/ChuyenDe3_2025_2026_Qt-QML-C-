#include <iostream>
#include <cstring>
using namespace std;

struct MyStruct {
    int a;
    float b;
    char c[10];
};

union MyUnion {
    int a;
    float b;
    char c[10];
};

int main() {
    MyStruct s;
    MyUnion u;

    cout << "-STRUCT-" << endl;
    s.a = 10;
    s.b = 3.14;
    strcpy(s.c, "Hello");
    cout << "Struct a: " << s.a << endl;
    cout << "Struct b: " << s.b << endl;
    cout << "Struct c: " << s.c << endl;
    cout << "Size of struct: " << sizeof(MyStruct) << " bytes" << endl;

    cout << endl;
    cout << "-UNION-" << endl;
    u.a = 10;
    cout << "Union a: " << u.a << endl;

    u.b = 3.14;
    cout << "Union b: " << u.b << endl;
    cout << "Union a (sau khi gán b): " << u.a << " (bị thay đổi!)" << endl;

    strcpy(u.c, "Hello");
    cout << "Union c: " << u.c << endl;
    cout << "Union a (sau khi gán c): " << u.a << " (bị thay đổi!)" << endl;
    cout << "Size of union: " << sizeof(MyUnion) << " bytes" << endl;

    return 0;
}
