#include "_Heap.h"
using namespace std;

void PrintTopk(_HeapDataType* a,int size_a)
{
    for(int i = 0;i < size_a;i++)
    {
        cout << "a[" << i <<"] :" << a[i] << endl;
    }

    cout << "***********" << endl;
}

void _HPInit(_HP* hp)
{
    MY_ASSERT(hp,"堆管理结构不存在");

    hp->a = nullptr;
    hp->size = hp->capacity = 0;
}

void swap(_HeapDataType* a,_HeapDataType* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void _HPDestroy(_HP* hp)
{
    MY_ASSERT(hp,"堆管理结构不存在");

    free(hp->a);//释放堆空间

    hp->a = nullptr; //释放堆指针
    hp->size =hp->capacity = 0;

    //free(hp);//释放堆管理空间  //错误，因为该结构不是malloc出现，无法free
}

void _AdjustUP(_HP* hp) //此时设置为建大堆,向上调整从堆底开始，所以不需要传递父子
{
    MY_ASSERT(hp,"堆管理结构不存在");
    MY_ASSERT(hp->a,"堆未开辟");

    int child = hp->size - 1;  //最小的孩子结点
    int parent = (child - 1) / 2;

    while(child > 0)
    {
        if(hp->a[child] > hp->a[parent])
        {
            swap(&hp->a[child],&hp->a[parent]); //交换父子
            child = parent;
            parent = (parent - 1) / 2 ;
        }
        else
        {
            break;
        }
    }
}

void _AdjustUP_use(_HeapDataType* a,int n) //此时设置为建大堆,向上调整从堆底开始，所以不需要传递父子
{

    int child = n - 1;  //最小的孩子结点
    int parent = (child - 1) / 2;

    while(child > 0)
    {
        if(a[child] > a[parent])
        {
            swap(&a[child],&a[parent]); //交换父子
            child = parent;
            parent = (parent - 1) / 2 ;
        }
        else
        {
            break;
        }
    }
}

void _AdjustDown(_HP* hp,int parent) //目前设置为恢复大堆     //向下调整需要在是堆的前提下进行调整，                                   
{                                                          //向下调整可以从某个结点开始，所以需要传递一个父结点
    MY_ASSERT(hp,"堆管理结构不存在");
    MY_ASSERT(hp->a,"堆未开辟");

    int child = parent * 2 + 1;

    while(child < hp->size)
    {
        if(child + 1 < hp->size && hp->a[child] < hp->a[child + 1])//判断向下时的更大/小值，此时小堆为小
        {
            //左右子树存在且不越界，此时右子树为更小值

            child++;//将比较对象切换为右结点
        }
        if(hp->a[child] > hp->a[parent])
        {
            swap(&hp->a[child],&hp->a[parent]); //交换父子
            parent = child;
            child = parent * 2 + 1;
        }
        else
        {
            break;
        }        
    }
}

void _AdjustDown_use(_HeapDataType* a,int n,int parent)
{
    MY_ASSERT(a,"堆未开辟");

    int child = parent * 2 + 1;

    while(child < n)
    {
        if(child + 1 <n && a[child] < a[child + 1])//判断向下时的更大/小值，此时小堆为小
        {
            //左右子树存在且不越界，此时右子树为更小值

            child++;//将比较对象切换为右结点
        }
        if(a[child] > a[parent])
        {
            swap(&a[child],&a[parent]); //交换父子
            parent = child;
            child = parent * 2 + 1;
        }
        else
        {
            break;
        }        
    }   
}

void _HPprint(_HP* hp)
{
    MY_ASSERT(hp,"堆管理结构不存在");
    MY_ASSERT(hp->a,"堆未开辟");
    MY_ASSERT(hp->size > 0,"堆为空");

    int cnt = 0;

    while(cnt < hp->size)
    {
        cout << "a[ " << cnt << " ] :" << hp->a[cnt] << endl;
        cnt++;
    }

    cout << "**********" << endl;
}

void _HpPush(_HP* hp,int x)
{
    //1.第一次有数据，开辟空间
    //2.后续再有数据 -------1.空间够，push 2.空间不够，扩容
    MY_ASSERT(hp,"堆管理结构不存在");

    if(hp->size == hp->capacity)
    {
       hp->capacity = hp->capacity == 0 ? 4 : hp->capacity * 2;
       _HeapDataType* tmp = (_HeapDataType* )realloc(hp->a,hp->capacity * sizeof(_HeapDataType));
        // _HeapDataType* tmp = (_HeapDataType* )realloc(hp->a,hp->capacity);
        //该错误使得堆元素结构被破坏，第二次扩容时系统无法识别上一次扩容信息（被值覆盖了），故申请失败

        if(nullptr == tmp)
        {
            perror("realloc failed");
        }
        hp->a = tmp; 
    }

    hp->a[hp->size] = x;
    hp->size++;

    _AdjustUP(hp);//插入后立马向上调整，使得堆成立 
}

void _HPPop(_HP* hp)//在建好堆的情况下，
{
    MY_ASSERT(hp,"堆管理结构不存在");
    MY_ASSERT(hp->a,"堆未开辟");
    MY_ASSERT(hp->size > 0,"堆为空");

    swap(&hp->a[0],&hp->a[hp->size - 1]); //交换堆顶和堆底后删除堆底，堆顶向下排序
    hp->size--;

    _AdjustDown(hp,0);
}

_HeapDataType HeapTop(_HP* hp)
{
    MY_ASSERT(hp,"堆管理结构不存在");
    MY_ASSERT(hp->a,"堆未开辟");

    return hp->a[0];
}

bool _HeapEmpty(_HP* hp)
{
    MY_ASSERT(hp,"堆管理结构不存在");
    MY_ASSERT(hp->a,"堆未开辟");    

    return hp->size == 0;
}

void Create_txt()
{
    FILE* fin = fopen("data.txt","w"); //注意写入方式打开文件，重写会被覆盖
    if(nullptr == fin)
    {
        perror("file open failed");
        return;
    }

    int n = FILE_NUM;  //向文件中写入100 0000个数据 100 0000*4*8 = 32 000 000bit = 400 0000Byte = 4MB
    srand(time(0));
    for(int i = 0;i < n;i++)
    {
        int x =( rand() + i) % n;
        fprintf(fin,"%d\n",x);
    }

    fclose(fin);
}

void TopK_min(int k) //获取堆中最小的前k个值，建大堆
{
    //1.读取文件前k个值储存在数组之中，使用插入进行建大堆
    FILE* Tout = fopen("data.txt","r");
    if(nullptr == Tout)
    {
        perror("file open failed");
        return;
    }

    _HeapDataType* min_array = (_HeapDataType*)malloc(sizeof(int) * k);
    for(int i = 0;i < k;i++)
    {
        fscanf(Tout,"%d",&min_array[i]);
        _AdjustUP_use(min_array,i + 1);
    }

    int file_rest = FILE_NUM - k;
    int x = 0;

    //2.后续插入进行比较，小于堆顶进行替换，向下重排
    while(file_rest--)
    {
        fscanf(Tout,"%d",&x);

        if(x < min_array[0])
        {
            swap(&x,&min_array[0]);
            _AdjustDown_use(min_array,k,0);
        }
    }

    //3.打印topk
    PrintTopk(min_array,k);

    //4.释放空间
    free(min_array);
}

void TopK_max()
{

}