#include <iostream>
#include <cstdint>
#include <iomanip>
using namespace std;

class Person
{
public:
    int _a = 1;
    int _f = 12;
};

class Teacher : virtual public Person
{
public:
    int b = 2;
};

class Student : virtual public Person
{
public:
    int c = 3;
};

class Last : public Teacher , public Student
{
public:
    int d = 4;
    int h = 5;
};

int main()
{
    Last l;
    l._a = 1;
    l._f = 12;
    l.b = 2;
    l.c = 3;
    l.d = 4;
    l.h = 5;

    cout << hex << showbase;

    auto base = reinterpret_cast<uintptr_t>(&l);
    auto teacher = reinterpret_cast<uintptr_t>(static_cast<Teacher*>(&l));
    auto student = reinterpret_cast<uintptr_t>(static_cast<Student*>(&l));
    auto person = reinterpret_cast<uintptr_t>(static_cast<Person*>(&l));

    cout << "&l       = " << base << '\n';
    cout << "Teacher* = " << teacher << ", offset=" << dec << (teacher - base) << '\n';
    cout << "Student* = " << hex << student << ", offset=" << dec << (student - base) << '\n';
    cout << "Person*  = " << hex << person << ", offset=" << dec << (person - base) << '\n';

    // 对于 GCC/Itanium ABI，首地址处通常是隐藏的 vptr，指向含虚基偏移信息的 vtable 区域。
    auto head_ptr = *reinterpret_cast<uintptr_t*>(&l);
    cout << hex << "head hidden ptr = " << head_ptr << '\n';

    auto words = reinterpret_cast<const uintptr_t*>(&l);
    cout << "first 4 words from object head:" << '\n';
    for (int i = 0; i < 4; ++i)
    {
        cout << "  [" << dec << i << "] = " << hex << words[i] << '\n';
    }

    cin.get();
}