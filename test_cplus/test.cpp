#include <iostream>
using namespace std;

class sum
{
public:
    sum()
    {
        _ret += _i;
        _i++;
    }

private:
    static int _i;
    static int _ret;
};

int sum::_i = 0;
int sum::_ret = 0;


int main()
{

    cin.get();
}