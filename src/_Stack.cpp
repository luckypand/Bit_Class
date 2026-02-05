#include "_Stack.h"

void _STInit(_ST** pst) //栈初始化
{
    if(nullptr == *pst)
    {
        *pst = (_ST *)malloc(sizeof(_ST));
    }

    (*pst)->a = nullptr;
    (*pst)->top = 0;
    (*pst)->capacity = 0;
}

void _STDestroy(_ST** pst) //栈的销毁
{
    MY_ASSERT(*pst,"");

    free((*pst)->a);                //释放数组
    (*pst)->a = nullptr;            //释放数组指针
    (*pst)->top = (*pst)->capacity = 0;
    free(*pst);                     //释放栈本身
    *pst = nullptr;                 //释放栈指针
    
    cout << "_ST is free" << endl;
}

void _STPush(_ST* pst, _STDatatype x) //压栈
{
    if(pst->top == pst->capacity) //压栈前进行判断，若是栈已满
    {
        (pst->capacity == 0) ? pst->capacity = 4 : (pst->capacity *= 2);
        _STDatatype* tmp = (_STDatatype*)realloc(pst->a,pst->capacity * sizeof(_STDatatype)); //转移空间一定要使用临时指针，
                                                                                              //防止空间开辟失败覆盖原内容
        if(nullptr == tmp)
        {
            perror("_STPush realloc failed");
            return;
        }          
        pst->a = tmp;            
    }

    pst->a[pst->top] = x; //压入数据
    (pst->top)++;         //top指向下一个
}

void _STPrint(_ST* pst)
{
    MY_ASSERT(pst->top >= 1,"栈已清空");

    for(int i = pst->top - 1;i >= 0;i--)
    {
        cout << pst->a[i] << endl;
    }

    cout << "此时的栈顶元素为" << pst->a[pst->top - 1] << endl;
}

void _STPop(_ST* pst)
{
    MY_ASSERT(pst,"");
    MY_ASSERT(pst->a,"");
    MY_ASSERT(pst->top >= 1 , "栈已清空");

    (pst->top)--;
}

_STDatatype STTop(_ST* pst)
{
    MY_ASSERT(pst,"");
    MY_ASSERT(pst->top >= 1,"栈已清空");

    cout << "此时的栈顶元素为" << pst->a[pst->top - 1] << endl;  
    return  pst->a[pst->top - 1];
}

bool _STEmpty(_ST* pst)
{
    MY_ASSERT(pst,"");
    MY_ASSERT(pst->a,"");

    return pst->top == 0;
}

int _STSize(_ST* pst)
{
    MY_ASSERT(pst,"");
    MY_ASSERT(pst->a,"");

    return pst->top;
}