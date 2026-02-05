#pragma once

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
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

typedef int LTDataType;
typedef struct ListNode
{
    struct ListNode* prev;
    struct ListNode* next;
    LTDataType x;
}LTNode;

LTNode* LTInit_(LTNode* phead);               //初始化
bool LTEmpty(LTNode* phead);                 //判空
void LTPrint(LTNode* phead);                 //打印
void LTPushFront(LTNode* phead,LTDataType x);//头插
void LTPopFront(LTNode* phead); //头删
void LTPushBack(LTNode* phead,LTDataType x); //尾插
void LTPopBack(LTNode* phead);//尾删

void LTInsert(LTNode* pos,LTDataType x);//指定位置增
void LTErase(LTNode* pos);//指定位置删
LTNode* LTFind(LTNode* phead,LTDataType x);//查
void LTDestroy(LTNode* phead);//释放链表

//复用插入实现头/尾 插/删
void LTPushFront_(LTNode* phead,LTDataType x);
void LTPushBack_(LTNode* phead,LTDataType x);
void LTPopFront_(LTNode* phead);
void LTPopBack_(LTNode* phead);


