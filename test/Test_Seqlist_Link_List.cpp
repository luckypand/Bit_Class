#include "_SeqList_Link_List.h"

void test_1()
{
    // int N = 10000;
    // srand(time(0));
    // SLTNode* plist = NULL;

    // for(int i = 0;i < N;i++)
    // {
    //   SLTPushFront(&plist,rand() % 10);  
    // }

    // SLTPrint(plist);

    SLTNode* plist = NULL;
    SLTPushFront(&plist,1);
    SLTPushFront(&plist,2);
    SLTPushFront(&plist,3);
    SLTPushFront(&plist,4);

    SLTPrint(plist);
}

void test_2()
{
    // int N = 10000;
    // srand(time(0));
    // SLTNode* plist = NULL;

    // for(int i = 0;i < N;i++)
    // {
    //   SLTPushBack(&plist,rand() % 10);  
    // }

    // SLTPrint(plist);

    SLTNode* plist = NULL;
    SLTPushBack(&plist,1);
    SLTPushBack(&plist,2);
    SLTPushBack(&plist,3);
    SLTPushBack(&plist,4);
    SLTPrint(plist);
    
    cout << endl;
    SLTPopBack(&plist);
    SLTPrint(plist);

    cout << endl;
    SLTPopBack(&plist);
    SLTPrint(plist);

    cout << endl;
    SLTPopBack(&plist);
    SLTPrint(plist);    

    cout << endl;
    SLTPopBack(&plist);
    SLTPrint(plist);    

    cout << endl;
    SLTPopBack(&plist);
    SLTPrint(plist);            
}

void Test_3()
{
    SLTNode* plist = NULL;
    SLTPushBack(&plist,1);
    SLTPushBack(&plist,2);
    SLTPushBack(&plist,3);
    SLTPushBack(&plist,4);
    SLTPrint(plist);

    cout << endl;
    SLTNode* pos = SLTFind(plist,2);
    SLTInsert(&plist,pos,5);
    SLTPrint(plist);

    cout << endl;
    SLTNode* pos_2 = SLTFind(plist,1);
    SLTInsert(&plist,pos_2,5);
    SLTPrint(plist);

}

void Test_4()
{
    SLTNode* plist = NULL;
    SLTPushBack(&plist,1);
    SLTPushBack(&plist,2);
    SLTPushBack(&plist,3);
    SLTPushBack(&plist,4);
    SLTPrint(plist); 

    cout << endl;
    SLTNode* pos = SLTFind(plist,1);
    SLTInsert_After(pos,5);
    SLTPrint(plist);

}

void Test_5()
{
    SLTNode* plist = NULL;
    SLTPushBack(&plist,1);
    SLTPushBack(&plist,2);
    SLTPushBack(&plist,3);
    SLTPushBack(&plist,4);
    SLTPrint(plist); 

    cout << endl;
    SLTNode* pos = SLTFind(plist,1);
    SLTDelete(&plist,pos);
    SLTPrint(plist);
    cout << endl;

    SLTNode* pos_2 = SLTFind(plist,2);
    SLTDelete(&plist,pos_2);
    SLTPrint(plist);
    cout << endl;

    SLTNode* pos_3 = SLTFind(plist,3);
    SLTDelete(&plist,pos_3);
    SLTPrint(plist);
    cout << endl;
    
    SLTNode* pos_4 = SLTFind(plist,4);
    SLTDelete(&plist,pos_4);
    SLTPrint(plist);    
    // cout << endl;
    // SLTNode* pos = SLTFind(plist,1);
    // SLTDelete_After(pos);
    // SLTPrint(plist);
}

void Test_assert()
{
    SLTNode* plist = NULL;
    SLTPushBack(&plist,1);
    SLTPushBack(&plist,2);
    SLTPushBack(&plist,3);
    SLTPushBack(&plist,4);
    SLTPrint(plist); 

    SLTInsert(&plist,nullptr,5);
}

int main()
{
    Test_assert();

    cin.get();
}