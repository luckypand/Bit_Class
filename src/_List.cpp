#include"_List.h"

LTNode* Creat_LTNode(LTDataType x)
{
    LTNode* newnode = (LTNode* )malloc(sizeof(LTNode));
    if(newnode == nullptr)
    {
        perror("malloc newnode failed");
        return nullptr;
    }

    newnode->prev = nullptr;
    newnode->next = nullptr;
    newnode->x = x;

    return newnode;
}

LTNode* LTInit(LTNode* phead) //进行头结点自指，以后该结点默认为永久头结点 
{ 
    phead = Creat_LTNode(-1);

    phead->next = phead;
    phead->prev = phead;

    return phead;
}

void LTPrint(LTNode* phead)  
{
    MY_ASSERT(phead);

    LTNode* cur = phead;

    while(cur->next != phead)
    {
        cout << cur->x << endl;
        cur = cur->next;
    }

    cout << cur->x << endl;
}

void LTPushFront(LTNode* phead,LTDataType x)
{
    MY_ASSERT(phead);

    LTNode* newnode = Creat_LTNode(x);
    LTNode* first = phead->next;  //头结点后第一个结点      

    phead->next = newnode;

    newnode->next = first;  
    newnode->prev = phead;

    first->prev = newnode;  
}

bool LTEmpty(LTNode* phead)
{
    MY_ASSERT(phead);

    if(phead->next == nullptr) //只剩头结点
    {
        return true;
    }

    return false;
}

void LTPopFront(LTNode* phead)
{
    MY_ASSERT(phead);

    if(LTEmpty(phead))//判空,即只剩头结点
    {
        cout << "链表已空" << endl;
    }

    phead->next = phead->next->next;
    phead->next->next->prev = phead;
}

void LTPopBack(LTNode* phead)
{
    
}

