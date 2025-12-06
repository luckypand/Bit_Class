#include "_SeqList_Link_List.h"

void SLTPrint(SLTNode* phead)
{
    if(phead == NULL)
    {
        cout << "empty" << endl;
    }

    SLTNode* cur = phead;
    while(cur != NULL)
    {
        cout << cur->x << endl;  //打印值
        cur = cur->next;         //迭代
    }

}

SLTNode* Creat_Node(SLTDataType x)  //产生一个新结点,插入值，返回地址
{
    SLTNode* newnode = (SLTNode *)malloc(sizeof(SLTNode));
    newnode->x = x;
    newnode->next = NULL;

    if(newnode == NULL)
    {
        perror("Create Node failed");
        return NULL;
    }

    return newnode;
}

void SLTPushFront(SLTNode** phead,SLTDataType x)
{
    SLTNode* newnode = Creat_Node(x);
    newnode->next = *phead;  //将新结点连接到原头结点

    *phead = newnode;       //由于需要修改一级指针内部值，所以需要二级指针
}

void SLTPushBack(SLTNode** phead,SLTDataType x)
{
    SLTNode* newnode = Creat_Node(x);

    if(*phead == NULL)
    {
        *phead = newnode;
        return;
    }

    SLTNode* Tail = *phead;
    while(Tail->next != NULL)
    {
        Tail = Tail->next;
    }

    Tail->next = newnode; //尾插    
}

void SLTPopFront(SLTNode** phead)
{
    MY_ASSERT(*phead); //判断为空

    SLTNode* del = *phead;
    *phead = (*phead)->next;

    // del->next = NULL;  //现代写法，释放空间后即失去访问del->next的权限,故不需要该部分
    free(del);
}

void SLTPopBack(SLTNode** phead)
{
    MY_ASSERT(*phead); 

    if((*phead)->next == NULL)  //删除最后一个元素
    {
        free(*phead);
        //*phead = NULL;
    }
    else //至少两个元素
    {
        // SLTNode* del = *phead;
        // SLTNode* Tail = *phead;

        // while(del->next != NULL)  //链表删除先断开后删除
        // {
        //     del = del->next;

        //     if(Tail->next->next != NULL)
        //     {
        //         Tail = Tail->next;
        //     }
        // }
        // Tail->next = NULL;

        // free(del);
        // del = NULL;

        SLTNode* Tail = *phead;
        while(Tail->next->next != NULL)
        {
            Tail = Tail->next;
        }

        free(Tail->next);
        Tail->next = NULL; //必须存在
    }
}

SLTNode* SLTFind(SLTNode* phead,SLTDataType x)
{
    MY_ASSERT(phead);

    SLTNode* cur = phead;
    while(cur != NULL)
    {
        if(cur->x == x)
        {
            return cur;
        }        
        cur = cur->next;

    }

    return NULL;
}

void SLTInsert(SLTNode** phead,SLTNode* pos,SLTDataType x) //先断开后插入
{
    assert(pos);
    MY_ASSERT(phead);
    MY_ASSERT(pos);

    SLTNode* prev = *phead;

    if(*phead == pos)  //插入的位置刚好是头
    {
        SLTPushFront(phead,x);
        return;
    }

    while(prev->next != pos)
    {
        prev = prev->next;
    }

    SLTNode* newnode = Creat_Node(x);
    prev->next = newnode;
    newnode->next = pos;

}

void SLTInsert_After(SLTNode* pos,SLTDataType x)  //先插入后断开
{
    MY_ASSERT(pos && "插入了一个空链表");  //该写法不适用于插入头结点,因为头结点要改变头指针的地址，需要二级指针

    SLTNode* newnode = Creat_Node(x);
    newnode->next = pos->next;
    pos->next = newnode;
}

void SLTDelete(SLTNode** phead,SLTNode* pos)
{
    MY_ASSERT(phead && "头指针不存在");
    MY_ASSERT(pos && "要删除的位置pos不存在");

    if(pos == *phead) //删了头结点
    {
        SLTPopFront(phead);//复用头删
        return;
    }

    SLTNode* pos_prev = *phead;
    while(pos_prev->next != pos)//找到pos的前一个指针
    {
        pos_prev = pos_prev->next;
    }
    pos_prev->next = pos->next;//先连接上

    //pos->next = NULL;//断开结点
    free(pos);
}

void SLTDelete_After(SLTNode* pos) //删除pos的下一个地址
{
    MY_ASSERT(pos && "删除地址不存在");
    MY_ASSERT(pos->next && "删除范围超出");  

    SLTNode* pos_after = pos->next;
    pos->next = pos_after->next;
    //pos_after->next = NULL;
    free(pos_after);
}