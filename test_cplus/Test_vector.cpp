#include "_vector.hpp"

void Test_1()
{
    Myvector::vector<int> v(3);
    v.push_back(4);
    v.push_back(4);
    v.push_back(4);
    v.push_back(4);
    v.push_back(4);
    v.push_back(4);
    v.push_back(4);
    v.push_back(4);
    v.push_back(7);

    for(auto& e : v)
    {
        cout << e << endl;
    }

    Myvector::vector<int>::iterator it = v.begin();
    while (it != v.end())
    {
        *it *= 10;
        cout << *it << " ";
        ++it;
    }
    cout << endl;

    for (auto e : v)
    {
        cout << e << " ";
    }
    cout << endl;
}

void test_vector2()
{
    // int i = 0;
    // int j(1);
    // int k = int(2);

    Myvector::vector<int*> v1;
    v1.resize(10);

    Myvector::vector<string> v2;
    //v2.resize(10, string("xxx"));
    v2.resize(10, "xxx");

    for (auto e : v1)
    {
        cout << e << " ";
    }
    cout << endl;

    for (auto e : v2)
    {
        cout << e << " ";
    }
    cout << endl;
}

void test_vector3()
{
    Myvector::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    v.push_back(4);
    v.push_back(5);
    v.push_back(6);
    v.push_back(7);

    for (auto e : v)
    {
        cout << e << " ";
    }
    cout << endl;

    Myvector::vector<int>::iterator it = v.begin() + 2;
    v.insert(it, 30);
    for (auto e : v)
    {
        cout << e << " ";
    }
    cout << endl;

    //v.insert(v.begin(), 30);
    v.insert(v.begin()+3, 30);
    for (auto e : v)
    {
        cout << e << " ";
    }
    cout << endl;
}

	void test_vector4()
	{
		Myvector::vector<int> v;
		v.push_back(1);
		v.push_back(2);
		v.push_back(3);
		v.push_back(4);
		v.push_back(5);
		v.push_back(6);
		v.push_back(7);

		for (auto e : v)
		{
			cout << e << " ";
		}
		cout << endl;

		auto pos = v.begin();
		v.erase(pos);

		for (auto e : v)
		{
			cout << e << " ";
		}
		cout << endl;

		v.erase(v.begin()+3);
		for (auto e : v)
		{
			cout << e << " ";
		}
		cout << endl;
	}

    	void test_vector5()
	{
		//std::vector<int> v;
		Myvector::vector<int> v;

		v.push_back(1);
		v.push_back(2);
		v.push_back(3);
		v.push_back(4);
		v.push_back(4);
		v.push_back(5);
		v.push_back(6);
		v.push_back(6);
		v.push_back(6);
		v.push_back(6);

		for (auto e : v)
		{
			cout << e << " ";
		}
		cout << endl;

		auto it = v.begin();
		while (it != v.end())
		{
			if (*it % 2 == 0)//Å¼ÊýÉ¾³ý
			{
				v.erase(it);
			}
			else//ÆæÊý±£Áô
			{
				++it;
			}
		}

		for (auto e : v)
		{
			cout << e << " ";
		}
		cout << endl;
	}

	void test_vector6()
	{
		Myvector::vector<string> v;
		v.push_back("111111111111111111111");
		v.push_back("111111111111111111111");
		v.push_back("111111111111111111111");
		v.push_back("111111111111111111111");
		v.push_back("111111111111111111111");


		for (auto e : v)
		{
			cout << e << " ";
		}
		cout << endl;
	}

	void test_vector7()
	{
		Myvector::vector<int> v1;
		v1.push_back(1);
		v1.push_back(1);
		v1.push_back(1);
		v1.push_back(1);
		v1.push_back(1);

		Myvector::vector<int> v2(v1);

		for (auto e : v1)
		{
			cout << e << " ";
		}
		cout << endl;

		for (auto e : v2)
		{
			cout << e << " ";
		}
		cout << endl;

		Myvector::vector<int> v3;
		v3.push_back(10);
		v3.push_back(20);
		v3.push_back(30);
		v3.push_back(40);

		v1 = v3;

		for (auto e : v1)
		{
			cout << e << " ";
		}
		cout << endl;
	}

	void test_vector8()
	{
		//vector<int> v0(10, 0);
		Myvector::vector<string> v1(10, "xxxx");

		for (auto e : v1)
		{
			cout << e << " ";
		}
		cout << endl;

		Myvector::vector<int> v2;
		v2.push_back(10);
		v2.push_back(20);
		v2.push_back(30);
		v2.push_back(40);

		Myvector::vector<int> v3(v2.begin(), v2.end());

		string str("hello world");
		Myvector::vector<int> v4(str.begin(), str.end());
		for (auto e : v3)
		{
			cout << e << " ";
		}
		cout << endl;

		for (auto e : v4)
		{
			cout << static_cast<char>(e) << " ";
		}
		cout << endl;
	}


int main()
{
    test_vector8();

    cin.get();
}