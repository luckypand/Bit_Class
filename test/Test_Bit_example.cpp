#include"Bit_example_inc.h"

void TestList1()
{
	_LTNode* plist = _LTInit();
	_LTPushBack(plist, 1);
	_LTPushBack(plist, 2);
	_LTPushBack(plist, 3);
	_LTPushBack(plist, 4);

	_LTPrint(plist);

	_LTPopBack(plist);
	_LTPrint(plist);

	_LTPopBack(plist);
	_LTPrint(plist);

	_LTPopBack(plist);
	_LTPrint(plist);

	_LTPopBack(plist);
	_LTPrint(plist);

	//_LTPopBack(plist);
	//_LTPrint(plist);

	_LTDestroy(plist);
	plist = NULL;
}

void TestList2()
{
	_LTNode* plist = _LTInit();
	_LTPushFront(plist, 1);
	_LTPushFront(plist, 2);
	_LTPushFront(plist, 3);
	_LTPushFront(plist, 4);
	_LTPrint(plist);

	_LTPopFront(plist);
	_LTPrint(plist);

	_LTPopFront(plist);
	_LTPrint(plist);

	_LTPopFront(plist);
	_LTPrint(plist);

	_LTPopFront(plist);
	_LTPrint(plist);

	/*_LTPopFront(plist);
	_LTPrint(plist);*/

	_LTDestroy(plist);
	plist = NULL;
}

void TestList3()
{
	_LTNode* plist = _LTInit();
	_LTPushFront(plist, 1);
	_LTPushFront(plist, 2);
	_LTPushFront(plist, 3);
	_LTPushFront(plist, 4);
	_LTPrint(plist);

	_LTNode* pos = _LTFind(plist, 3);
	if (pos)
	{
		_LTInsert(pos, 30);
	}
	_LTPrint(plist);

	_LTDestroy(plist);
	plist = NULL;
}

void TestList4()
{
    _LTNode* plist = _LTInit();
    _LTPushBack(plist,1);
    _LTPushBack(plist,2);
    _LTPushBack(plist,3);
    _LTPrint(plist);

}

int main()
{
	TestList4();

    std::cin.get();
	return 0;
}