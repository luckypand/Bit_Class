#pragma once
#include <iostream>
#include <cassert>
#include <stdbool.h>

using namespace std;

#ifdef DEBUG
#define MY_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "Assertion failed: " << #condition << std::endl; \
            std::cerr << "Message: " << message << std::endl; \
            std::cerr << "File: " << __FILE__ << " Line: " << __LINE__ \
                      << " Function: " << __func__ << std::endl; \
            std::cout << "按回车键继续..." << std::endl; \
            std::cin.get(); \
            std::abort(); \
        } \
    } while(0)
#else
#define MY_ASSERT(condition, message) ((void)0)
#endif

typedef int _QueueDataType;

typedef struct Queue_Node
{
    struct Queue_Node* next;
    _QueueDataType x;
}Node;

typedef struct Queue_list //单独封装一个管理队列的结构体
{
    Node* _qHead;
    Node* _qTail;
    int size;
}Queue;

void _QueueInit(Queue* pq);
void _QueueDestroy(Queue* pq);
void _QueuePrint(Queue* pq);
void _QueuePush(Queue* pq,_QueueDataType x);
void _QueuePop(Queue* pq);
_QueueDataType QueueFront(Queue* pq);
_QueueDataType QueueBack(Queue* pq);
int _QueueSize(Queue* pq);
bool _QueueEmpty(Queue* pq);