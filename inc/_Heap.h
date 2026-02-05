//使用堆存储顺序二叉树
#pragma once
#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <time.h>

#define NUM              100
#define FILE_NUM         1000000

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

typedef int _HeapDataType;
typedef struct Heap
{
    _HeapDataType* a;
    int size;
    int capacity;
}_HP;

void swap(_HeapDataType* a,_HeapDataType* b);
void _HPInit(_HP* hp);
void _HPDestroy(_HP* hp);
void _AdjustUP(_HP* hp);
void _AdjustUP_use(_HeapDataType* a,int n);
void _AdjustDown(_HP* hp,int parent);
void _AdjustDown_use(_HeapDataType* a,int n,int parent);
void _HPprint(_HP* hp);
void _HpPush(_HP* hp,int x);
void _HPPop(_HP* hp);
_HeapDataType HeapTop(_HP* hp);
bool _HeapEmpty(_HP* hp);

void Create_txt();
void TopK_min(int k);//建大堆寻找最小的Topk
void TopK_max();//建小堆寻找最大的Topk