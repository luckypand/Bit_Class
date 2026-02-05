#include"_List.h"

void Test_1() 
{
    LTNode* list = nullptr;     //≤‚ ‘Õ∑≤Â
    list = LTInit_(list);
    LTPushFront(list,1);
    LTPushFront(list,2);
    LTPushFront(list,3);
    LTPushFront(list,4);
    LTPushFront(list,5);
    LTPrint(list);

    LTPopFront(list);           //≤‚ ‘Õ∑…æ
    LTPrint(list);
    LTPopFront(list);
    LTPrint(list);
    LTPopFront(list);
    LTPrint(list);
    LTPopFront(list);
    LTPrint(list);
    LTPopFront(list);
    LTPrint(list); 
    LTPopFront(list);
    LTPrint(list);     

    LTPopFront(list);    
    LTPrint(list);                
}

void Test_2()
{
    LTNode* list = nullptr;     //≤‚ ‘Œ≤≤Â
    list = LTInit_(list);
    LTPushBack(list,1);
    LTPushBack(list,2);
    LTPushBack(list,3);
    LTPushBack(list,4);
    LTPushBack(list,5);
    LTPrint(list);

    LTPopBack(list);           //≤‚ ‘Œ≤…æ 
    LTPrint(list);
    LTPopBack(list);
    LTPrint(list);
    LTPopBack(list);
    LTPrint(list);
    LTPopBack(list);
    LTPrint(list);
    LTPopBack(list);
    LTPrint(list);
    LTPopBack(list);
    LTPrint(list);                    
} 

void Test_3()
{
    LTNode* list = nullptr;     //≤‚ ‘÷∏∂®Œª÷√‘ˆ
    list = LTInit_(list);
    LTPushBack(list,1);
    LTPushBack(list,2);
    LTPushBack(list,3);
    LTPushBack(list,4);
    LTPushBack(list,5);
    LTPrint(list); 

    LTNode* pos_1 = LTFind(list,1);
    LTInsert(pos_1,6);
    LTPrint(list);
    
    LTNode* pos_2 = LTFind(list,5);
    LTInsert(pos_2,9);
    LTPrint(list); 

    LTNode* pos_3 = LTFind(list,5);
    LTInsert(pos_3,8);
    LTPrint(list);

    LTDestroy(list);     
}     

void Test_4()
{
    LTNode* list = nullptr;     //≤‚ ‘÷∏∂®Œª÷√‘ˆ
    list = LTInit_(list);
    LTPushBack(list,1);
    LTPushBack(list,2);
    LTPushBack(list,3);
    LTPrint(list); 

    LTDestroy(list); 
    list = nullptr;
}

void Test_5()
{
    LTNode* list = nullptr;     
    list = LTInit_(list);
    LTPushFront_(list,1);   
    LTPushFront_(list,2);   
    LTPushFront_(list,3);   
    LTPrint(list);      
}

void Test_6()
{
    LTNode* list = nullptr;     //≤‚ ‘÷∏∂®Œª÷√‘ˆ
    list = LTInit_(list);
    LTPushBack_(list,1);
    LTPushBack_(list,2);
    LTPushBack_(list,3);
    LTPrint(list);

    LTPopBack_(list);
    LTPrint(list);
    LTPopBack_(list);
    LTPrint(list);  
    LTPopBack_(list);
    LTPrint(list); 

    LTPopBack_(list);
    LTPrint(list);    
         
}

int main()
{
    Test_1();
    
    cin.get();
}
