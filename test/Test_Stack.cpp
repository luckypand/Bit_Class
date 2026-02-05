#include "_Stack.h"

void Test_1()
{
    _ST* st_list = nullptr;
    _STInit(&st_list);
    _STPush(st_list,1);
    _STPrint(st_list);
    _STPush(st_list,2);
    _STPrint(st_list);
    _STPush(st_list,3);
    _STPrint(st_list);
    _STPush(st_list,4);
    _STPrint(st_list);

    _STPop(st_list);
    _STPrint(st_list);
    _STPop(st_list);
    _STPrint(st_list);
    _STPop(st_list);
    _STPrint(st_list);
    _STPop(st_list);
    _STPrint(st_list);

    _STDestroy(&st_list);  
    //free的时候卡住需要手动执行，原因在于realloc内存时只申请了元素个数而
    //忘记换为字节数，导致释放空间时出现后半部分值需要手动释放，无法通过free
    //进行释放（因为后续的值虽然写入，但不属于realloc的管理空间）
}

int main()
{
    Test_1();

    cin.get();
}