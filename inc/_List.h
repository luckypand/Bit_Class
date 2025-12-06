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

LTNode* LTInit(LTNode* phead);               //初始化
bool LTEmpty(LTNode* phead);                 //判空
void LTPrint(LTNode* phead);                 //打印
void LTPushFront(LTNode* phead,LTDataType x);//头插
void LTPopFront(LTNode* phead); //头删
void LTPopBack(LTNode* phead); //尾插
//尾删