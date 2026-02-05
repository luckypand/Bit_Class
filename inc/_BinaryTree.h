#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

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

/**********二叉树结构**********/
typedef int _BTDataType;
typedef struct BinaryTreeNode
{
    _BTDataType data;
    struct BinaryTreeNode* left;
    struct BinaryTreeNode* right;
}_BTNode;

_BTNode* BuyNode(_BTDataType x);
void PrevOrder(_BTNode* root);   //前序遍历
void InOrder(_BTNode* root);     //中序遍历
void PostOrder(_BTNode* root);   //后序遍历
void LevelOrder(_BTNode* root);  //层序遍历

bool TreeComplete(_BTNode* root); //判断二叉树是否为完全二叉树


_BTDataType BinaryTreeSize(_BTNode* root);      // 二叉树节点个数
_BTDataType BinaryTreeLeafSize(_BTNode* root);  // 二叉树叶子节点个数
_BTDataType BinaryTreeLevelKSize(_BTNode* root, int k);// 二叉树第k层节点个数
_BTNode* BinaryTreeFind(_BTNode* root, _BTDataType x);// 二叉树查找值为x的节点
_BTDataType TreeHeight(_BTNode* root);          // 二叉树高度

_BTNode* TreeCreate(char* a, int* pi);              // 二叉树创建
void Destroy_tree(_BTNode* root);                   // 二叉树销毁

/**********队列结构**********/
typedef _BTNode* BTQueueDataType;
typedef struct Queue_Node
{
    struct Queue_Node* next;
    BTQueueDataType x;
}Node;

typedef struct Queue_list //单独封装一个管理队列的结构体
{
    Node* _qHead;
    Node* _qTail;
    int size;
}Queue;

void BTQueueInit(Queue* pq);
void BTQueueDestroy(Queue* pq);
void BTQueuePrint(Queue* pq);
void BTQueuePush(Queue* pq,BTQueueDataType x);
void BTQueuePop(Queue* pq);
BTQueueDataType BTQueueFront(Queue* pq);
BTQueueDataType BTQueueBack(Queue* pq);
int BTQueueSize(Queue* pq);
bool BTQueueEmpty(Queue* pq);
