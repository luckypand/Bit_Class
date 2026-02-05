#include <_Queue.h>

void Test_1()
{
    Queue q;
    _QueueInit(&q);

    _QueuePush(&q,1);
    _QueuePrint(&q);
    _QueuePush(&q,2);
    _QueuePrint(&q);
    _QueuePush(&q,3);
    _QueuePrint(&q);
    _QueuePush(&q,4);
    _QueuePrint(&q);

    _QueuePop(&q);   
    _QueuePrint(&q);
    _QueuePop(&q);   
    _QueuePrint(&q);
    _QueuePop(&q);   
    _QueuePrint(&q);
    _QueuePop(&q);   
    _QueuePrint(&q);     
    _QueuePop(&q);   
    _QueuePrint(&q);       

    _QueueDestroy(&q);
}

void Test_2()
{
    Queue q;
    _QueueInit(&q);

    _QueuePush(&q,1);
    _QueuePush(&q,2);
    _QueuePush(&q,3);
    _QueuePush(&q,4);
    _QueuePrint(&q);

    cout << "Queue Head" << ":" << QueueFront(&q) << endl;
    cout << "Queue Tail" << ":" << QueueBack(&q) << endl;

    _QueueDestroy(&q);
}

int main()
{
    Test_2();

    cin.get();
}