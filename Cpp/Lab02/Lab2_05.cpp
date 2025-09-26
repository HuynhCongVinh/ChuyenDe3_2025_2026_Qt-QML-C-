#include <iostream>
using namespace std;

// Hàm nạp chồng (Function Overloading) 
int add(int a, int b) {
    return a + b;
}

double add(double a, double b) {
    return a + b;
}

string add(string a, string b) {
    return a + b;
}

// Toán tử nạp chồng (Operator Overloading)
class Point {
private:
    int x, y;
public:
    Point(int _x = 0, int _y = 0) : x(_x), y(_y) {}

    // Nạp chồng toán tử +
    Point operator + (const Point &p) {
        return Point(x + p.x, y + p.y);
    }

    void display() const {
        cout << "(" << x << ", " << y << ")";
    }
};

int main() {
    cout << "Demo Function Overloading\n";
    cout << "add(int, int): " << add(2, 3) << endl;
    cout << "add(double, double): " << add(2.5, 3.7) << endl;
    cout << "add(string, string): " << add(string("Hello "), string("World")) << endl;

    cout << "\n Demo Operator Overloading\n";
    Point p1(2, 3), p2(4, 5);
    Point p3 = p1 + p2; // sử dụng toán tử + đã nạp chồng
    cout << "p1 + p2 = ";
    p3.display();
    cout << endl;

    return 0;
}
