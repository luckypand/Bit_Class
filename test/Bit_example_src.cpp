#include"Bit_example_inc.h"

_LTNode* Buy_LTNode(_LTDataType x)
{
	_LTNode* newnode = (_LTNode*)malloc(sizeof(_LTNode));
	if (newnode == NULL)
	{
		perror("malloc fail");
		return NULL;
	}

	newnode->data = x;
	newnode->next = NULL;
	newnode->prev = NULL;
	return newnode;
}

_LTNode* _LTInit()
{
	_LTNode* phead = Buy_LTNode(-1);
	phead->next = phead;
	phead->prev = phead;

	return phead;
}

void _LTPrint(_LTNode* phead)
{
	assert(phead);

	printf("guard<==>");
	_LTNode* cur = phead->next;
	while (cur != phead)
	{
		printf("%d<==>", cur->data);
		cur = cur->next;
	}
	printf("\n");
}

bool _LTEmpty(_LTNode* phead)
{
	assert(phead);

	return phead->next == phead;
}

void _LTPushBack(_LTNode* phead, _LTDataType x)
{
	assert(phead);

	_LTInsert(phead, x);

	//_LTNode* tail = phead->prev;
	//_LTNode* newnode = Buy_LTNode(x);

	//tail->next = newnode;
	//newnode->prev = tail;
	//newnode->next = phead;
	//phead->prev = newnode;
}

//void _LTPushFront(_LTNode* phead, _LTDataType x)
//{
//	assert(phead);
//	_LTNode* newnode = Buy_LTNode(x);
//
//	newnode->next = phead->next;
//	phead->next->prev = newnode;
//
//	phead->next = newnode;
//	newnode->prev = phead;
//}

void _LTPushFront(_LTNode* phead, _LTDataType x) 
{
	/*assert(phead);
	_LTNode* newnode = Buy_LTNode(x);
	_LTNode* first = phead->next;

	phead->next = newnode;
	newnode->prev = phead;

	newnode->next = first;
	first->prev = newnode;*/

	_LTInsert(phead->next, x);
}

void _LTPopBack(_LTNode* phead)
{
	assert(phead);
	assert(!_LTEmpty(phead));
	_LTErase(phead->prev);

	/*_LTNode* tail = phead->prev;
	_LTNode* tailPrev = tail->prev;

	free(tail);
	tailPrev->next = phead;
	phead->prev = tailPrev;*/

}

//void _LTPopFront(_LTNode* phead)
//{
//	assert(phead);
//	assert(!_LTEmpty(phead));
//
//	_LTNode* next = phead->next;
//
//	/*phead->next = next->next;
//	phead->next->prev = phead;
//	free(next);*/
//
//	phead->next = next->next;
//	next->next->prev = phead;
//	free(next);
//}

void _LTPopFront(_LTNode* phead)
{
	assert(phead);
	assert(!_LTEmpty(phead));

	_LTErase(phead->next);

	//_LTNode* first = phead->next;
	//_LTNode* second = first->next;

	//phead->next = second;
	//second->prev = phead;

	//free(first);
}

_LTNode* _LTFind(_LTNode* phead, _LTDataType x)
{
	assert(phead);

	_LTNode* cur = phead->next;
	while (cur != phead)
	{
		if (cur->data == x)
		{
			return cur;
		}

		cur = cur->next;
	}

	return NULL;
}

// 在pos之前插入
void _LTInsert(_LTNode* pos, _LTDataType x)
{
	assert(pos);

	_LTNode* prev = pos->prev;
	_LTNode* newnode = Buy_LTNode(x);

	// prev newnode pos
	prev->next = newnode;
	newnode->prev = prev;
	newnode->next = pos;
	pos->prev = newnode;
}

// 删除pos位置的值
void _LTErase(_LTNode* pos)
{
	assert(pos);

	_LTNode* posPrev = pos->prev;
	_LTNode* posNext = pos->next;

	posPrev->next = posNext;
	posNext->prev = posPrev;
	free(pos);
}

void _LTDestroy(_LTNode* phead)
{
	assert(phead);

	_LTNode* cur = phead->next;
	while (cur != phead)
	{
		_LTNode* next = cur->next;
		free(cur);
		cur = next;
	}

	
	free(phead);
}