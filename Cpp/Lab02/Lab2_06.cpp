#include <iostream>
using namespace std;

// Hàm sử dụng truyền tham trị
void hamThamTri(int a) {
    a = a * 2;  // Thay đổi giá trị của a trong hàm
    cout << "Trong hamThamTri, a = " << a << endl;
}

// Hàm sử dụng truyền tham chiếu
void hamThamChieu(int &b) {
    b = b * 2;  // Thay đổi giá trị của b trực tiếp
    cout << "Trong hamThamChieu, b = " << b << endl;
}

int main() {
    int x = 5;
    int y = 10;

    cout << "Trước khi gọi hàm: x = " << x << ", y = " << y << endl;

    // Gọi hàm truyền tham trị
    hamThamTri(x);
    cout << "Sau khi gọi hamThamTri: x = " << x << endl;  // x không thay đổi

    // Gọi hàm truyền tham chiếu
    hamThamChieu(y);
    cout << "Sau khi gọi hamThamChieu: y = " << y << endl;  // y bị thay đổi

    return 0;
}
