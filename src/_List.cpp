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

LTNode* LTInit_(LTNode* phead) //进行头结点自指，以后该结点默认为永久头结点 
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
    cout << endl;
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

    // if(phead->next == phead) //只剩头结点，注意双向链表的判空条件！
    // {
    //     return true;
    // }

    // return false;

    return phead->next == phead; 
}

void LTPopFront(LTNode* phead)
{
    MY_ASSERT(phead);
    // MY_ASSERT(!LTEmpty(phead));

    if(LTEmpty(phead))//判空,即只剩头结点
    {
        cout << "链表已空" << endl;
        return;
    }

    LTNode* first = phead->next;

    phead->next = first->next;
    first->next->prev = phead;

    free(first);
}

void LTPushBack(LTNode* phead,LTDataType x) //尾插
{
    MY_ASSERT(phead);

    LTNode* newnode = Creat_LTNode(x);
    
    LTNode* Tail = phead;
    while(Tail->next != phead)
    {
        Tail = Tail->next;
    }

    Tail->next = newnode;
    newnode->prev = Tail;
    newnode->next = phead;
    phead->prev = newnode;

}

void LTPopBack(LTNode* phead)
{
    MY_ASSERT(phead);
    if(LTEmpty(phead))
    {
        cout << "链表已空" << endl;
        return; 
    }

    LTNode* Tail = phead;
    while(Tail->next != phead)
    {
        Tail = Tail->next;
    }

    Tail->prev->next = phead;
    phead->prev = Tail->prev;

    free(Tail);
}

void LTInsert(LTNode* pos,LTDataType x) //插入在pos之前
{
    MY_ASSERT(pos);

    LTNode* newnode = Creat_LTNode(x);
    LTNode* prev = pos->prev;

    prev->next = newnode;
    pos->prev = newnode;
    //pos->next->prev = newnode;
    newnode->next = pos;
    newnode->prev = prev;
}

void LTErase(LTNode* pos)  //删除pos
{
    MY_ASSERT(pos);

    LTNode* prev = pos->prev;  
    prev->next = pos->next;
    pos->next->prev = prev;
    
    free(pos);
}

LTNode* LTFind(LTNode* phead,LTDataType x)
{
    LTNode* ret = phead->next;

    while(ret->x != x)
    {
        ret = ret->next;
        if(ret == phead)
        {
            return nullptr;
        }
    }

    return ret;
}   

void LTDestroy(LTNode* phead)
{
    MY_ASSERT(phead);

    LTNode* del = phead->next;
    LTNode* next = del->next;

    while(del != phead)
    {   
        next = next->next;//将next迭代放在开始
        free(del);
        del = next;
        //next = next->next;//危险操作,放在这最后一次会访问第一个已经释放的结点
    }

    free(del); //释放头结点
}

void LTPushFront_(LTNode* phead,LTDataType x)
{
    MY_ASSERT(phead);

    LTInsert(phead->next,x);
}

void LTPushBack_(LTNode* phead,LTDataType x)
{
    MY_ASSERT(phead);

    LTInsert(phead,x);
}

void LTPopFront_(LTNode* phead) 
{
    MY_ASSERT(phead);
    MY_ASSERT(!LTEmpty(phead));

    LTErase(phead->next);
}

void LTPopBack_(LTNode* phead)
{
    MY_ASSERT(phead);
    MY_ASSERT(!LTEmpty(phead));

    LTErase(phead->prev);
}