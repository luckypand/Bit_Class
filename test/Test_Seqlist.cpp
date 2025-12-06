#include <iostream>
#include <time.h>
#include "_SeqList.h"

using namespace std;

int main()
{
    SL sl;
    SeqList_Init(&sl);

    // int N = 10000;
    // srand(time(0));
    
    // for(int i = 0;i < N;i++)
    // {
    //     SLPushBack(&sl,rand());
    // }

    SLPushBack(&sl,1);
    SLPushBack(&sl,2);
    SLPushBack(&sl,3);
    SLPushBack(&sl,4);
    SLPushBack(&sl,5);
    SLPushBack(&sl,6);
    SLPushBack(&sl,7);

    SLPrint(&sl);

    SLInsert(&sl,14,0);  //该命令导致闪退,原因是assert没有正常给出信息，而是直接暴力退出!!!
    SLErase(&sl,4);
    SLErase(&sl,4);

    cout << SLFind(&sl,7)<< endl;
    cout << SLFind(&sl,10) << endl;

    SLModify(&sl,4,15);
    SLPrint(&sl);       

    SeqList_Destroy(&sl); 
    cin.get();
}

