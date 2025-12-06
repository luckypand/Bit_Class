#include <iostream>
#include <vector>
#include "_SeqList.h"  // 假设这是您的顺序表头文件
using namespace std;

// 您的自定义断言宏定义
#ifdef DEBUG
#define MY_ASSERT(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "Assertion failed: " << #condition << std::endl; \
            std::cerr << "File: " << __FILE__ << " Line: " << __LINE__ << std::endl; \
            std::cerr << "Function: " << __func__ << std::endl; \
            \
            std::cout << "按回车键继续..." << std::endl; \
            std::cin.get(); \
            std::abort(); \
        } \
    } while(0)
#else
#define MY_ASSERT(condition) ((void)0)
#endif

int main() 
{
    const char* ctr = "try";
    cout << ctr << endl;
    cout << ctr[0] << endl;
    cout << *(ctr+1) << endl;
    cout << ctr[1] << endl;
    cout << (void*)ctr << endl;

    std::cin.get();
}
