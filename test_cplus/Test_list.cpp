#include "_list.hpp"
using namespace Mylist;

void Test1()
{
    _list<int> lt;
    lt.push_back(1);
    lt.push_back(2);
    lt.push_back(3);
    lt.push_back(4);

    print_container(lt);
}

void test_list2()
{
	_list<int> lt;
	lt.push_back(1);
	lt.push_back(2);
	lt.push_back(3);
	lt.push_back(4);
	lt.push_back(5);
	
	for (auto e : lt)
	{
		cout << e << " ";
	}
	cout << endl;

	//lt.reverse();

	for (auto e : lt)
	{
		cout << e << " ";
	}
	cout << endl;

	lt.sort(greater<int>());

	for (auto e : lt)
	{
		cout << e << " ";
	}
	cout << endl;
}

int main()
{
    test_list2();

    cin.get();
}