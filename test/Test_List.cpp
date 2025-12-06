#include"_List.h"

void Test_1()
{
    LTNode* list = nullptr;
    list = LTInit(list);
    LTPushFront(list,1);
    LTPushFront(list,2);
    LTPushFront(list,3);
    LTPushFront(list,4);
    LTPushFront(list,5);
    LTPrint(list);

}

int main()
{
    Test_1();
    
    cin.get();
}
