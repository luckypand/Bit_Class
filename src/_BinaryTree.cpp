#include "_BinaryTree.h"
#include <ctime>
#include <cstdio>

void BTQueueInit(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");
    pq->_qHead = nullptr;
    pq->_qTail = nullptr;
    pq->size = 0;

    cout << "队列已初始化" << endl;
}

void BTQueueDestroy(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");

    //1.队列内容销毁，仿造单链表销毁方式
    Node* Del = pq->_qHead;
    while(nullptr != Del)
    {
        Node* next = Del->next;
        free(Del);
        Del = next;
    }
    //2.销毁指向队列内容的指针
    pq->_qHead = nullptr;
    pq->_qTail = nullptr;
    pq->size = 0;

    cout << "队列已经销毁" << endl;
}

void BTQueuePrint(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");
    if(nullptr == pq->_qHead)
    {
        cout << "Queue Empty" << endl;
        cout << "***********" << endl;
        return;
    }

    int cnt = 0;
    Node* cur = pq->_qHead;
    while(nullptr != cur)
    {
        cout << "Queue" << "[" << cnt << "] :" << cur->x << endl;
        cnt++;
        cur = cur->next;
    }

    cout << "***********" << endl;
}

void BTQueuePush(Queue* pq,BTQueueDataType x)
{
    MY_ASSERT(pq,"队列结构未创建");
    //1.推入的为第一个 2.推入的非第一个
    Node* newnode = (Node* )malloc(sizeof(Node));
    newnode->next = nullptr;
    newnode->x = x;
    //1.第一个
    if(nullptr == pq->_qHead)
    {
        pq->_qHead = pq->_qTail = newnode; 
        pq->size++;
        return;
    }
    //2.非第一个
    pq->_qTail->next = newnode;
    pq->_qTail = pq->_qTail->next;

    pq->size++;
}

void BTQueuePop(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");
    MY_ASSERT(pq->size > 0,"队列为空,无法删除"); 

    //进行链表头删,先进先出
    Node* del = pq->_qHead;
    pq->_qHead = pq->_qHead->next;

    //先断开后释放
    del->next = nullptr;
    free(del);
    pq->size--; //别忘记
}

BTQueueDataType BTQueueFront(Queue* pq) //返回队头
{
    MY_ASSERT(pq,"队列结构未创建");
    if(nullptr == pq->_qHead)
    {
        cout << "Queue Empty" << endl;
        cout << "***********" << endl;
        return nullptr;
    }

    // cout << "Queue" << "[0] :" << pq->_qHead->x << endl;
    return pq->_qHead->x;
}

BTQueueDataType BTQueueBack(Queue* pq)//返回队尾
{
    MY_ASSERT(pq,"队列结构未创建");
    if(nullptr == pq->_qHead)
    {
        cout << "Queue Empty" << endl;
        cout << "***********" << endl;
        return nullptr;
    }  

    //cout << "Queue" << "["<< (pq->size) -1 <<"] :" << pq->_qTail->x << endl;
    return pq->_qTail->x;
}

int BTQueueSize(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");

    return pq->size;
}

bool BTQueueEmpty(Queue* pq)
{
    MY_ASSERT(pq,"队列结构未创建");

    return pq->size == 0;
}

//二叉树相应函数
_BTNode* BuyNode(_BTDataType x)
{
    _BTNode* newnode = (_BTNode*)malloc(sizeof(_BTNode));
    if(nullptr == newnode)
    {
        perror("newnode malloc failed");
    }

    newnode->data = x;
    newnode->left = nullptr;
    newnode->right = nullptr;

    return newnode;
}

void PrevOrder(_BTNode* root)
{
    if(nullptr == root)
    {
        cout << "root->data :" << "n" << endl; 
        return;
    }

    cout << "root->data :" << root->data << endl;
    PrevOrder(root->left);
    PrevOrder(root->right);
    //遍历顺序根左右

}

void InOrder(_BTNode* root)
{
    if(nullptr == root)
    {
        cout << "root->data :" << "n" << endl; 
        return;
    }

    InOrder(root->left);
    cout << "root->data :" << root->data << endl;
    InOrder(root->right); 
    //遍历顺序左根右
}

void PostOrder(_BTNode* root)
{
    if(nullptr == root)
    {
        cout << "root->data :" << "n" << endl; 
        return;
    }

    PostOrder(root->left);
    PostOrder(root->right);     
    cout << "root->data :" << root->data << endl;   
    //遍历顺序左右根    
}

/*层序遍历*/
// 1.将当前队列里的结点排出
// 2、放入其左右子结点入队列
// 3.一轮结束后统计队列长队,作为while判断的条件进行下一轮队列排出
void LevelOrder(_BTNode* root)  
{
    Queue q;
    BTQueueInit(&q);

    // 1.先将根结点放入
    MY_ASSERT(root,"root does not exist");

    BTQueuePush(&q,root);
    int LevelSize = 1;
    int Level = 1;
    cout << "BTree floor [" << Level<< "] is :" << endl;

    // 2.两次循环，外层判断队列是否为空，内存判断LevelSize是否为0
    while(!BTQueueEmpty(&q))
    {
        while(LevelSize--) //判断本层是否被队列推空
        {
            _BTNode* front = BTQueueFront(&q);
            BTQueuePop(&q);

            cout << front->data << endl;
            if(front->left)
            {
                BTQueuePush(&q,front->left); 
            }
            
            if(front->right)
            {
                BTQueuePush(&q,front->right);  
            }                  

        }
        LevelSize = BTQueueSize(&q);
        cout << "BTree floor [" << ++Level << "] is :" << endl;
    }

    BTQueueDestroy(&q);
}

/*判断完全二叉树*/
// 1.进行层序遍历
// 2、如果出现了一个null后还有值则非完全二叉树
// 3.否则为完全二叉树

bool TreeComplete(_BTNode* root)
{
    Queue q;
    BTQueueInit(&q);

    MY_ASSERT(root,"root does not exist");

    BTQueuePush(&q,root);
    int LevelSize = 1;
    int Level = 1;
    int null_flag = 0;    //判断是否已经出现过null

    cout << "BTree floor [" << Level<< "] is :" << endl;

    while(!BTQueueEmpty(&q))
    {
        while(LevelSize--) 
        {

            _BTNode* front = BTQueueFront(&q);
            BTQueuePop(&q);

            if(nullptr == front) //出现了一个null
            {
                null_flag = 1;
                continue;
            }

            if(front && null_flag)
            {
                cout << "This tree is not CompleteTree X" << endl;
                return false;
            }

            cout << front->data << endl;

            BTQueuePush(&q,front->left); //层序全部放入，无论是否为空
            BTQueuePush(&q,front->right);                   

        }
        LevelSize = BTQueueSize(&q);
        cout << "BTree floor [" << ++Level << "] is :" << endl;
    }
    BTQueueDestroy(&q);

    cout << "This tree is CompleteTree √" << endl;
    return true;
}

/*二叉树节点个数*/
//1.二叉树的结点个数 = 左子树 + 右子树 +　自己

_BTDataType BinaryTreeSize(_BTNode* root)   
{
    return root == nullptr ? 0 : BinaryTreeSize(root->left) + BinaryTreeSize(root->right) + 1;
}

/*二叉树叶子节点个数*/
//1.叶子结点 = 左子树叶子结点 +右子树叶子结点

_BTDataType BinaryTreeLeafSize(_BTNode* root) 
{
    if(nullptr == root)
    {
        return 0;
    }
    else if(!root->left && !root->right)
    {
        return 1;
    }
    else
    {
        return BinaryTreeLeafSize(root->left) + BinaryTreeLeafSize(root->right);        
    }
}

/*二叉树第k层节点个数*/
//1.二叉树第k层节点个数 = 第k - 1层的左子树结点数 +　第k - 1层的右子树结点数
_BTDataType BinaryTreeLevelKSize(_BTNode* root, int k)
{
    if(nullptr == root)
    {
        return 0;
    }
    else if(root && k == 1)
    {
        return 1;
    }
    else
    {
        return BinaryTreeLevelKSize(root->left,k - 1) + BinaryTreeLevelKSize(root->right,k - 1);        
    }
}

/*二叉树查找值为x的节点*/
// 1.值为x的结点 = 左子树找到的x结点 或 右子树找到的x结点
_BTNode* BinaryTreeFind(_BTNode* root, _BTDataType x)
{
    if(nullptr == root)
    {
        return nullptr;
    }
    else if(x == root->data)
    {
        return root;
    }
    else
    {
        // _BTNode* tmp1 = BinaryTreeFind(root->left,x);
        // _BTNode* tmp2 = BinaryTreeFind(root->right,x);
        // _BTNode* OR_rst = (_BTNode*)((uintptr_t)tmp1 | (uintptr_t)tmp2);

        // return OR_rst;

        return  (_BTNode*)((uintptr_t)BinaryTreeFind(root->left,x) | (uintptr_t)BinaryTreeFind(root->right,x));
    }
}

/*二叉树高度*/
// 1.高度 = 左子树或者右子树更大的部分 + 自己的高度(+1)
_BTDataType TreeHeight(_BTNode* root)
{
    if(nullptr == root)
    {
        return 0;
    }

    return TreeHeight(root->left) > TreeHeight(root->right) ? \
    TreeHeight(root->left) + 1 : TreeHeight(root->right) + 1;
}

/*二叉树递归创建*/
// 1.创建一个二叉树 = 创建左子树 + 创建右子树 +　自己
// 2.以前序为例
_BTNode* TreeCreate(char* a, int* pi)  //a代表前/中/后 序中的一种字符组合，                               
{                                      //序列以#代表空,pi代表从何处开始访问a
    if(a[(*pi)] == '#') 
    {
        (*pi)++;
        return nullptr;
    }      

    _BTNode* root = BuyNode(a[(*pi)++]);  //储存了字符的ASCII值 
    root->left = TreeCreate(a,pi);  
    root->right = TreeCreate(a,pi); 

    return root;        
}

/*二叉树递归销毁*/
// 1.先销毁左树
// 2.销毁右树
// 3.销毁本身
void Destroy_tree(_BTNode* root)
{
    if(nullptr == root)
    {
        return;
    }

    Destroy_tree(root->left);
    Destroy_tree(root->right);
    free(root);
}