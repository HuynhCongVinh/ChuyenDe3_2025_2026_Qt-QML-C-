#include <iostream>
using namespace std;

// Biến toàn cục
int globalVar = 10;

void demoFunction() {
    int localVar = 5;

    // Biến tĩnh - tồn tại suốt chương trình
    static int staticVar = 0;
    staticVar++;

    cout << "Trong hàm demoFunction():\n";
    cout << "  localVar (auto): " << localVar << " (tồn tại khi hàm chạy)\n";
    cout << "  staticVar (static): " << staticVar << " (tồn tại suốt chương trình, giữ giá trị qua các lần gọi)\n";
}

// Biến toàn cục tĩnh: chỉ truy cập được trong file này
static int fileStaticVar = 100;

int main() {
    cout << " Demo các loại biến trong C++ \n";

    // Biến tự động (auto) - khai báo trong hàm main()
    int autoVar = 20;
    cout << "autoVar (local - auto): " << autoVar << " (chỉ tồn tại trong hàm main)\n";

    // Biến toàn cục
    cout << "globalVar (global): " << globalVar << " (tồn tại suốt chương trình, truy cập mọi nơi)\n";

    // Biến tĩnh toàn cục
    cout << "fileStaticVar (global static): " << fileStaticVar << " (chỉ dùng trong file này)\n";

    // Biến hằng (const)
    const int constVar = 42;
    cout << "constVar (const): " << constVar << " (không thay đổi giá trị)\n";

    // Biến cấp phát động (dynamic) - dùng new/delete
    int* dynamicVar = new int(99);
    cout << "dynamicVar (dynamic): " << *dynamicVar << " (tồn tại đến khi delete)\n";

    // Gọi hàm 2 lần để thấy static hoạt động
    demoFunction();
    demoFunction();

    delete dynamicVar; // Giải phóng bộ nhớ động
    cout << "dynamicVar đã được giải phóng.\n";

    return 0;
}
