#pragma once
#include<iostream>
#include<assert.h>
#include<cstring>
#include <limits>
using namespace std;

#ifdef DEBUG
#define MY_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "Assertion failed: " << #condition << std::endl; \
            std::cerr << "Message: " << message << std::endl; \
            std::cerr << "File: " << __FILE__ << " Line: " << __LINE__ \
                      << " Function: " << __func__ << std::endl; \
            std::cout << "按回车键继续..." << std::endl; \
            std::cin.get(); \
            std::abort(); \
        } \
    } while(0)
#else
#define MY_ASSERT(condition, message) ((void)0)
#endif

namespace Mystring
{
    ostream& operator<<(ostream& out, const string& s);
    istream& operator>>(istream& in, string& s);

    class string
    {
    public:
        const static size_t nops;
        typedef char* iterator;
        typedef const char* const_iterator;

        iterator begin()
        {
            return _str;
        }
        
        iterator end()
        {
            return _str + _size;
        }

        const_iterator begin() const
        {
            return _str;
        }

        const_iterator end() const
        {
            return _str + _size;
        }

        void swap(string& s);          //交换string
        string(const char* str = "");  //同时实现基础构造和char*类型的拷贝构造
        string(const string& str);      //拷贝构造(Modern clpus)

        string& operator=(string tmp);  //拷贝赋值(Modern clpus)
        ~string();                      //析构函数

        const char& operator[](size_t pos) const; //声明只读
        char& operator[](size_t pos);             //声明可读可写
        const size_t& size() const;               //声明只读有效数据大小
        const size_t& capacity() const;           //声明只读空间容量
        const char* str() const;                  //声明只读string内容
        void reserve(size_t n = 0);               //扩容
        void resize(size_t n = 0,char ch = '\0');              //截断或填充
        const size_t find(char ch, size_t pos = 0) const;     //从指定位置开始查找某个字符
        const size_t find(const char* sub, size_t pos = 0) const;  //从指定位置开始查找字符串

        void push_back(char ch);                  //向string类最后推入新字符
        void append(const char* str);             //向string类最后推入新字符串   
        string& operator+=(char ch);              //重载追加单字符
        string& operator+=(const char* ch);       //重载追加字符串
        void insert(size_t pos, char ch);         //插入单字符
        void insert(size_t pos, const char* str); //插入字符串
        void erase(size_t pos, size_t len = nops);//删除指定长度的字符
        bool operator<(const string& s) const;    //重载<
        bool operator<=(const string& s) const;   //重载<=
        bool operator==(const string& s) const;   //重载==
        bool operator>(const string& s) const;    //重载>
        bool operator>=(const string& s) const;   //重载>=
        bool operator!=(const string& s) const;   //重载!=
        friend ostream& operator<<(ostream& out, const string& s);
        friend istream& operator>>(istream& in, string& s);

    private:
        char* _str; 
        size_t _capacity;        
        size_t _size;        
    };
}

// ┌─────────────────────────────────────────┐
// │           bit::string 类               │
// ├─────────────────────────────────────────┤
// │  成员变量 (3个)                         │
// │    ? char* _str        → 动态数组指针   │
// │    ? size_t _size      → 当前字符数     │
// │    ? size_t _capacity  → 容量（不含\0） │
// │    ? static size_t npos → 无效位置标记  │
// ├─────────────────────────────────────────┤
// │  三大默认成员函数（现代写法）            │
// │    ? 构造函数 (const char*)             │
// │    ? 拷贝构造 (swap技巧)                │
// │    ? 赋值重载 (传值swap技巧)            │
// │    ? 析构函数                           │
// ├─────────────────────────────────────────┤
// │  迭代器支持                             │
// │    ? iterator / const_iterator          │
// │    ? begin() / end()                    │
// ├─────────────────────────────────────────┤
// │  元素访问                               │
// │    ? operator[] (读写/只读)             │
// │    ? c_str()                            │
// ├─────────────────────────────────────────┤
// │  容量操作                               │
// │    ? size() / capacity()                │
// │    ? reserve() / resize() / clear()     │
// ├─────────────────────────────────────────┤
// │  修改操作（核心难点）                  │
// │    ? push_back / append / +=            │
// │    ? insert (单字符/字符串)              │
// │    ? erase                              │
// ├─────────────────────────────────────────┤
// │  字符串操作                             │
// │    ? find (字符/子串)                   │
// │    ? substr                             │
// ├─────────────────────────────────────────┤
// │  比较运算符                             │
// │    ? < == <= > >= !=                    │
// ├─────────────────────────────────────────┤
// │  非成员函数                             │
// │    ? operator<< (流输出)                │
// │    ? operator>> (流输入，用buff优化)     │
// └─────────────────────────────────────────┘