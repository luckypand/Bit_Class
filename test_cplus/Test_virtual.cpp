#include <iostream>

using namespace std;
typedef void(*VPTRF)();

class Base {
public:
	Base()
		:a(10)
	{

	}
	inline virtual void func1() { cout << "Base::func1" << endl; }
	//virtual static void func2() { cout << "Base::func2" << endl; }
private:
	int a = 0;
};

class Derive :public Base {
public:
	virtual void func1() { cout << "Derive::func1" << endl; }
	virtual void func3() { cout << "Derive::func3" << endl; }
	virtual void func4() { cout << "Derive::func4" << endl; }
	void func5() { cout << "Derive::func5" << endl; }
private:
	int b;
};

void PrintVirtual_Func(VPTRF vTable[],size_t size)
{
	cout << "ptr :" << vTable << endl;
	for(size_t i = 0;i < size;i++)
	{
		printf(" µÚ%uµØÖ·:0x%p,->",(unsigned int)i,(void*)vTable[i]);
		VPTRF f = vTable[i];
		f();
	}
}

int main()
{
    Base a;
    Derive b;
    PrintVirtual_Func(*(VPTRF**)&a,1);
    PrintVirtual_Func(*(VPTRF**)&b,3);
    cin.get();
}