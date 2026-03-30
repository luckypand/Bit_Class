#include"_Date.h"

void Test_1()
{
    Date d1(2022,12,3);
    Date d2(2022,12,3);

    cout << "d1 < d2,result is : " << (d1 < d2) << endl;
}

void Test_2()
{
    Date d1(2022,12,3);
    d1 += 12900;
    Date d2 = {2021,12,24};
    d2 = d1 + 3;

    d2.Print();
}

void Test_3()
{
    Date d1(2022,12,3);
    Date d2(2012,3,4);
    int d3 = (d1 - d2);

    cout << d3 << endl;
}

int main()
{
    Test_3();

    cin.get();
}