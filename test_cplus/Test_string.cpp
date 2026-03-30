#include "_String.h"

void Test_1()
{
    Mystring::string s1("Hello");
    Mystring::string s2(s1);
    Mystring::string s3;
    s3 = s1;

}

void Test_2()
{
    Mystring::string s1("Hello");
    s1[2] = 'E';
    cout << s1.size() << endl;
    cout << s1.capacity() << endl;
    cout << s1.str() << endl;
}

void Test_3()
{
    Mystring::string s1("Hello World");
    s1.reserve(20);
    s1.resize(40,'c');
    cout << s1.str() << endl;
}

void Test_4()
{
    Mystring::string s1("Hello World");
    s1.erase(2,100);
    cout << s1.str() << endl;    
}

void Test_5()
{
    Mystring::string s1("Hello World");
    cin >> s1;
    cout << s1;
}

int main()
{
    Test_5();

    cin.get();
}