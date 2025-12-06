#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <iostream>
#include <time.h>
using namespace std;

// 您的自定义断言宏定义
#ifdef DEBUG
#define MY_ASSERT(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "Assertion failed: " << #condition << std::endl; \
            std::cerr << "File: " << __FILE__ << " Line: " << __LINE__ << std::endl; \
            std::cerr << "Function: " << __func__ << std::endl; \
            \
            std::cout << "按回车键继续..." << std::endl; \
            std::cin.get(); \
            std::abort(); \
        } \
    } while(0)
#else
#define MY_ASSERT(condition) ((void)0)
#endif

typedef int SLTDataType;
typedef struct SListNode
{
    SLTDataType x;    //链表值
    struct SListNode* next;     //链表next指针
}SLTNode;

void SLTPrint(SLTNode* phead);                              //打印
void SLTPushFront(SLTNode** phead,SLTDataType x);           //头插
void SLTPushBack(SLTNode** phead,SLTDataType x);             //尾插
void SLTPopFront(SLTNode** phead);             //头删
void SLTPopBack(SLTNode** phead);             //尾删

// 单链表查找
SLTNode* SLTFind(SLTNode* phead,SLTDataType x);
// 在pos之前插入(两种实现)
void SLTInsert(SLTNode** phead,SLTNode* pos,SLTDataType x);
void SLTInsert_After(SLTNode* pos,SLTDataType x);    
// 删除pos位置的值（两种实现）
void SLTDelete(SLTNode** phead,SLTNode* pos);
void SLTDelete_After(SLTNode* pos);
