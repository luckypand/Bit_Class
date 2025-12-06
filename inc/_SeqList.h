#pragma once
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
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

typedef int _SeqList_Type;

typedef struct _SeqList
{
    _SeqList_Type* arr;  //动态存储空间
    size_t size;        
    size_t capacity;
}SL;

void SeqList_Init(SL* psl);
void SeqList_Destroy(SL* psl);
void CheckCapacity(SL* sl);
void SLPrint(SL* sl);                                //打印顺序表的内容
void SLPushBack(SL* sl,_SeqList_Type x);             //尾插
void SLPushFront(SL* sl,_SeqList_Type x);            //头插
void SLPopBack(SL* sl);                              //尾删
void SLPopFront(SL* sl);                             //头删

void SLInsert(SL* sl, int pos, _SeqList_Type x);       //插入
void SLErase(SL* sl, int pos);                        //删除
// 找到返回下标，没有找到返回-1
int SLFind(SL* sl, _SeqList_Type x);                   //查找
void SLModify(SL* sl, int pos, _SeqList_Type x);       //修改