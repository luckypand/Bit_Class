#include "_Heap.h"
using namespace std;

void PrintArray(_HeapDataType* a,int size_a)
{
    for(int i = 0;i < size_a;i++)
    {
        cout << "a[" << i <<"] :" << a[i] << endl;
    }

    cout << "***********" << endl;
}

void _HeapSort_Push(_HeapDataType* a,int size_a)  //堆排实现排序：1.利用原数组建新堆top+pop覆盖原数组
{
    _HP hp;
    _HPInit(&hp);

    for(int i = 0;i < size_a;i++) //以a中元素为底开始建堆
    {
        _HpPush(&hp,a[i]);    //hp内数组已经有序
    }
    
    cout << "_HeapSort_Push建堆结果为:" << endl;
    _HPprint(&hp);  

    int i = 0;
    int end = hp.size - 1;

    while(end >= 0)  //建堆完成后将顶部依次赋给原数组
    {
        a[i++] = HeapTop(&hp);  //取堆顶最值到数组
        _HPPop(&hp);            //Pop已经完成了交换和重排
        end--;
    }

    for(int i = 0;i < size_a;i++)
    {
        cout << a[i] << endl;
    }

    _HPDestroy(&hp);
}

void _HeapSort_Push_2(_HeapDataType* a,int size_a)//堆排实现排序:2.在原数组上直接建堆后不断调整有序
{
    //1.先建原堆 2.交换首尾 3.重新向下排序 
    cout << "原数组为:" << endl;
    PrintArray(a,size_a);    

    for(int i = (size_a - 1 - 1) / 2;i >= 0;i--) 
    {
        _AdjustDown_use(a,size_a,i);             //原数组建堆
    }

    cout << "_HeapSort_Push_2建堆结果为:" << endl;
    PrintArray(a,size_a);

    int end = size_a - 1;
    while(end >= 0)  //建堆完成后开始首尾进行排序,大堆排升序
    {
        swap(a[0],a[end]);   //大端和树底交换   
        _AdjustDown_use(a,end,0);  //end传入的是想要进行调整的堆大小
        end--;
    }

    PrintArray(a,size_a);
}

void Test_1()
{
    srand(time(0));

    _HP hp;
    _HPInit(&hp);

    for(int i = 0;i < 5;i++)
    {
        int x = rand() % 7;
        _HpPush(&hp,x);
    }

    _HPprint(&hp);

    _HPPop(&hp);
    _HPprint(&hp);

    _HPPop(&hp);
    _HPprint(&hp);

    _HPPop(&hp);
    _HPprint(&hp);

    _HPDestroy(&hp);
}

void Test_2()
{
    int a[NUM] = {};
    int cnt = sizeof(a) / sizeof(int);

    srand(time(0));
    for(int i = 0;i < NUM;i++)
    {
        int x = rand() % 50;
        a[i] = x;
    }   

    _HeapSort_Push(a,cnt);
}

void Test_3()
{
    int a[NUM] = {};
    int size_a = sizeof(a) / sizeof(int);

    srand(time(0));
    for(int i = 0;i < NUM;i++)
    {
        int x = rand() % 50;
        a[i] = x;
    }   

    _HeapSort_Push_2(a,size_a);
}

void Test_Bug()
{
    int a[5] = {2,0,4,1,3};
    int size_a = sizeof(a) / sizeof(int);

    _HeapSort_Push_2(a,size_a);
}

void Test_topk()
{
    Create_txt();
}

int main()
{
    // Test_topk();
    TopK_min(5);

    cin.get();
}