#include <_Queue.h>

void _QueueInit(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");
    pq->_qHead = nullptr;
    pq->_qTail = nullptr;
    pq->size = 0;

    cout << "队列已初始化" << endl;
}

void _QueueDestroy(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");

    //1.队列内容销毁，仿造单链表销毁方式
    Node* Del = pq->_qHead;
    while(nullptr != Del)
    {
        Node* next = Del->next;
        free(Del);
        Del = next;
    }
    //2.销毁指向队列内容的指针
    pq->_qHead = nullptr;
    pq->_qTail = nullptr;
    pq->size = 0;

    cout << "队列已经销毁" << endl;
}

void _QueuePrint(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");
    if(nullptr == pq->_qHead)
    {
        cout << "Queue Empty" << endl;
        cout << "***********" << endl;
        return;
    }

    int cnt = 0;
    Node* cur = pq->_qHead;
    while(nullptr != cur)
    {
        cout << "Queue" << "[" << cnt << "] :" << cur->x << endl;
        cnt++;
        cur = cur->next;
    }

    cout << "***********" << endl;
}

void _QueuePush(Queue* pq,_QueueDataType x)
{
    MY_ASSERT(pq,"队列结构未创建");
    //1.推入的为第一个 2.推入的非第一个
    Node* newnode = (Node* )malloc(sizeof(Node));
    newnode->next = nullptr;
    newnode->x = x;
    //1.第一个
    if(nullptr == pq->_qHead)
    {
        pq->_qHead = pq->_qTail = newnode; 
        pq->size++;
        return;
    }
    //2.非第一个
    pq->_qTail->next = newnode;
    pq->_qTail = pq->_qTail->next;

    pq->size++;
}

void _QueuePop(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");
    MY_ASSERT(pq->size > 0,"队列为空,无法删除"); 

    //进行链表头删,先进先出
    Node* del = pq->_qHead;
    pq->_qHead = pq->_qHead->next;

    //先断开后释放
    del->next = nullptr;
    free(del);
    pq->size--; //别忘记
}

_QueueDataType QueueFront(Queue* pq) //返回队头
{
    MY_ASSERT(pq,"队列结构未创建");
    if(nullptr == pq->_qHead)
    {
        cout << "Queue Empty" << endl;
        cout << "***********" << endl;
        return -1;
    }

    // cout << "Queue" << "[0] :" << pq->_qHead->x << endl;
    return pq->_qHead->x;
}

_QueueDataType QueueBack(Queue* pq)//返回队尾
{
    MY_ASSERT(pq,"队列结构未创建");
    if(nullptr == pq->_qHead)
    {
        cout << "Queue Empty" << endl;
        cout << "***********" << endl;
        return -1;
    }  

    //cout << "Queue" << "["<< (pq->size) -1 <<"] :" << pq->_qTail->x << endl;
    return pq->_qTail->x;
}

int _QueueSize(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");

    return pq->size;
}

bool _QueueEmpty(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");

    return pq->size == 0;
}
