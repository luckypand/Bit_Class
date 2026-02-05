#pragma once
#include<iostream>
#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#include<stdbool.h>

typedef int _LTDataType;
typedef struct ListNode
{
	struct ListNode* next;
	struct ListNode* prev;
	_LTDataType data;
}_LTNode;

_LTNode* _LTInit();                                //初始化
void _LTPrint(_LTNode* phead);                     //打印

bool _LTEmpty(_LTNode* phead);                     //判空
void _LTPushBack(_LTNode* phead, _LTDataType x);
void _LTPushFront(_LTNode* phead, _LTDataType x);
void _LTPopBack(_LTNode* phead);
void _LTPopFront(_LTNode* phead);

_LTNode* _LTFind(_LTNode* phead, _LTDataType x);

// 在pos之前插入
void _LTInsert(_LTNode* pos, _LTDataType x);
// 删除pos位置的值
void _LTErase(_LTNode* pos);
void _LTDestroy(_LTNode* phead);