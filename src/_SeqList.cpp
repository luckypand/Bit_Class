#include "_SeqList.h"
#include <iostream>
#include <cstdlib>

void SeqList_Init(SL* psl)
{
    psl->size = 0;
    psl->capacity = 4;
    psl->arr = (_SeqList_Type *)malloc(sizeof(_SeqList_Type) * psl->capacity); //申请空间

    if(!psl->arr)//没开成功空间
    {
        perror("空间开辟失败");
        return;
    }
}

void SeqList_Destroy(SL* psl)
{
    free(psl->arr);   //释放空间
    psl->arr = nullptr;

    psl->size = 0;
    psl->capacity = 0;

    cout << "空间已经释放" << endl;
}

void CheckCapacity(SL* sl)      //检查空间大小
{   
    //检查到了空表
    if(sl->arr == nullptr)
    {
        SeqList_Init(sl);
    }

    //检查到了满表,容量加倍,额外再申请内存
    if(sl->size >= sl->capacity) 
    {
        _SeqList_Type* tmp = (_SeqList_Type *)realloc(sl->arr,sizeof(_SeqList_Type) * sl->capacity * 2); //开新空间

        if(tmp == nullptr)
        {
            perror("扩容失败");
            return;
        }

        sl->arr = tmp;
        sl->capacity *= 2;
    }
}

void SLPrint(SL* sl)  //打印顺序表的内容
{
    _SeqList_Type* cur = sl->arr;

    if(sl->size == 0)
    {
        perror("数据表空，无打印内容");
        return;
    }

    for(size_t i = 0;i < sl->size;i++)
    {
        cout << "第" << i + 1 << "为" <<":" << *cur << endl; //转换为存储的数据类型的指针
        cur++;        
    }

    cout << endl;
}

void SLPushBack(SL* sl,_SeqList_Type x)             //尾插
{
    //1.如果sl为空指针
    //2.如果插入时刚好空间溢出
    //3.正常插入
    CheckCapacity(sl);

    *(sl->arr + sl->size) = x;   //插入元素
    sl->size++;                     //更新size

    //cout << sl->arr + sl->size - 1 << endl;         //打印插入地址
}
 
void SLPushFront(SL* sl,_SeqList_Type x)             //头插
{ 
    CheckCapacity(sl);                              //检查空表和满表

    for(int i = sl->size;i >= 0;i--)                //挪动数据
    {
        sl->arr[i] = sl->arr[i - 1];                 //向后挪位
    }

    *sl->arr = x;
    sl->size++;
}

void SLPopBack(SL* sl)                              //尾删
{
    if(sl->arr == nullptr)
    {
        perror("顺序表未申请空间");
        return;
    }

    if(sl->size == 0)
    {
        perror("顺序表为空,无法删除");
        return;        
    }

    sl->size--;
}

void SLPopFront(SL* sl)                             //头删
{
    if(sl->arr == nullptr)
    {
        perror("顺序表未申请空间");
        return;
    }

    if(sl->size == 0)
    {
        perror("顺序表为空,无法删除");
        return;
    }

    //后挪前,从头挪防止丢数据
    _SeqList_Type* cur = sl->arr;

    for(size_t i = 1;i < sl->size;i++)
    {
        cur[i - 1] = cur[i];
    }

    sl->size--;
}

void SLInsert(SL* sl, int pos, _SeqList_Type x)  //pos指的是插入到第pos个数后边
{
    //空地址和空间外的插入检查
    assert(sl);
    MY_ASSERT(pos >= 0 && (size_t) pos <= sl->size);
    // assert(pos >= 0 && (size_t) pos <= sl->size);

    CheckCapacity(sl); //检查容量

    //插入，将pos后的数组全都右移动,再插入pos处x
    int end = sl->size - 1;
    while(end >= pos)
    {
        sl->arr[end + 1] = sl->arr[end];
        end--;
    }
    
    sl->arr[pos] = x;
    sl->size++;
}

void SLErase(SL* sl, int pos)  //删除第pos处后一个值
{
    assert(sl);
    assert(pos >= 0 && (size_t)pos < sl->size);

    //左移使用start
    size_t start = pos + 1;  //
    while(start < sl->size)
    {
        sl->arr[start - 1] = sl->arr[start];
        start++;
    }

    sl->size--;
}

int SLFind(SL* sl, _SeqList_Type x)  //查找
{
    assert(sl);
    
    for(int i = 0;(size_t)i < sl->size;i++)
    {
        if(sl->arr[i] == x)
        {
            return i;
        }
    }

    return -1;
}

void SLModify(SL* sl, int pos, _SeqList_Type x)
{
    assert(sl);
    assert(pos >= 0 && (size_t)pos < sl->size);

    sl->arr[pos] = x;
}