#include <iostream>
#include <string>

using namespace std;

int main()
{
    // 1. 输出测试
    cout << ">>> C++ 中文测试" << endl;
    string msg = "你好，世界！";
    cout << "内容: " << msg << endl;

    // 2. 输入测试
    string input;
    cout << "请输入一句中文: ";
    getline(cin, input);

    // 3. 断点调试测试区域
    // --- 在此处设置断点 ---

    // 观察 input 变量的值
    cout << "你输入的是: " << input << endl;

    return 0;
}