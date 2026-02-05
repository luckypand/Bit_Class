#include "_Sort.h"

void _swap(int* a,int *b)
{
    int tmp = *b;
    *b = *a;
    *a = tmp;
}

void PrintArray(int* a, int n)
{
    for(int i = 0;i < n;i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;
}

void PrintArray_BE(int* a, int begin, int end)
{
    for(int i = begin;i <= end;i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;
}

void BubbleSort(int* a,int n)
{
    for(int j = n - 1;j > 0;j--) //判断n - 1次即可
    {
        for(int i = 0;i < j;i++) //j是判断的右边界
        {
            if(a[i] > a[i + 1])
            {
                _swap(a+i,a+i+1);
            }
        }
    }
}

void BubbleSort_improve(int* a,int n) //加入早停优化
{

}

void InsertSort(int* a,int n)
{
    int finish = 0; //表示是否已经找到了cur应该插入的位置
    int prev = 0;
    int cur = prev + 1;

    while(cur < n)
    {
        if(a[cur] < a[prev])//插入一个需要判断的数
        {
            finish = 0;
            int tmp = a[cur];

            for(int i = prev;i >= 0 && finish == 0;i--)
            {
                if(a[i] < tmp) 
                {
                    a[i + 1] = tmp;
                    finish = 1;
                }
                else
                {
                    a[i + 1] = a[i];
                }
            } 
            if(finish == 0) //没找到比tmp还小的,tmp就是最小的
            {
                a[0] = tmp;  
            }             
        }
        cur++;
        prev++;
    }
}

void InsertSort_improve(int* a,int n)
{
    int prev = 0;
    int cur = prev + 1;

    while(cur < n)
    {
        if(a[cur] < a[prev])//插入一个需要判断的数
        {
            int tmp = a[cur];
            int tmp_i = 0;

            for(int i = prev;i >= 0 && a[i] > tmp;i--)
            {
                a[i + 1] = a[i];
                tmp_i = i;
            }

            a[tmp_i] = tmp;        
        }

        cur++;
        prev++;
    }
}

//每次遍历选择最大最小放在首位
void SelectSort(int* a, int n) 
{
    int start = 0;
    int end = n - 1;

    while(start < end)
    {
        int max = a[end];  //***迭代算法中注意，永远使用数组内的内容作为初始值
        int min = a[start];
        int maxi = end;
        int mini = start;

        for(int i = start;i <= end;i++)
        {
            if(a[i] > max)
            {
                max = a[i];
                maxi = i;
            }

            if(a[i] < min)
            {
                min = a[i];
                mini = i;
            }
        }        
        _swap(a+start,a+mini);
        _swap(a+end,a+maxi);

        start++;
        end--;        
    }
}

//希尔排序:相当于分组的插入排序
void ShellSort(int* a, int n)
{
    int gap = n;

    while(gap > 1)  //最外层分gap
    {
        gap = gap / 3 + 1;  //保证最后一次是1
        int gap_start = 0;  //每层gap的起始值

        for(int i = gap_start;i < gap;i++) //一组gap要执行的分组排布
        {
            int prev = i;
            int cur = prev + gap;
            while(cur < n) //该次gap组里的退出条件
            {
                if(a[cur] < a[prev])//插入一个需要判断的数
                {
                    int tmp = a[cur];
                    int tmp_i = i;

                    for(int j = prev;j >= gap_start && a[j] > tmp;j -= gap)
                    {
                        a[j + gap] = a[j];
                        tmp_i = j;
                    }

                    a[tmp_i] = tmp;        
                }

                cur += gap;
                prev += gap;
            }            
        }
    }
}

//非递减序列，建大堆
//向下调整效率高
void Adjust_down(int* a,int n,int root)//需要保证已成堆的情况使用 
{
    int parent = root;
    int child = 2 * parent + 1;

    while(parent < n) //父节点没到底
    {
        //选择子结点中更大的进行比较(保证右结点不超过数组)
        if(child + 1 < n && a[child + 1] > a[child])
        {
            child++;
        }

        if(child < n && a[parent] < a[child])
        {
            _swap(&a[parent],&a[child]);
        }

        parent = child;
        child = child * 2 + 1;
    }
}

void HeapSort(int* a, int n) //堆排序
{
    for(int i = (n - 1 - 1) /2;i >= 0;i--) //第一次建立好完整的堆,自下而上(建堆成功)
    {
        Adjust_down(a,n,i);
    }

    while(n--)
    {
        _swap(&a[0],&a[n]);  //交换首尾
        Adjust_down(a,n,0);      //从头开始重新建堆
    }
}

//优化快排，三数取中
int Getindexmid(int*a,int left,int right)
{
    int mid = (left + right) / 2;
    if(a[mid] > a[left])   //   中 左   
    {
        if(a[right] > a[mid])  //右中左
        {
            return mid;
        }
        else if(a[mid] > a[right] && a[right] > a[left]) //中 右 左
        {
            return right;
        }
        else   //中 左 右
        {
            return left;
        }
    }
    else  //左 >= 中
    {
        if(a[right] > a[left]) //右 左 中 
        {
            return left;
        }
        else if(a[left] > a[right] && a[right] > a[mid]) // 左 右 中
        {
            return right;
        }
        else // 左 中 右
        {
            return mid;
        }
    }
}

//挖坑法：有序非递减数列 = 左有序 + 右有序
void QuickSort_dig(int* a, int left, int right)
{
    if(left >= right)
    {
        return;
    }

    int index = Getindexmid(a,left,right);  //三数取中优化
    _swap(&a[left],&a[index]);              //将取中数换至最左
    int pit = left;                         //pit为坑位，存储挖的下标

    int key = a[pit]; //key存储对应坑位值
    int begin = left;
    int end = right;

    while(begin < end)
    {
        //左挖坑，从右向左找小于key的值
        while(a[end] >= key && end > begin)
        {
            end--;
        }
        if(a[end] < key)
        {
            a[begin] = a[end];
            pit = end;
        }
        //从左向右找大于key的值
        while(a[begin] <= key && begin < end)
        {
            begin++;
        }
        if(a[begin] > key)
        {
            a[end] = a[begin];
            pit = begin;
        }    
    }

    a[pit] = key;
    // /**test**/
    // PrintArray(a,right - left + 1); 
    // /**test**/

    QuickSort_dig(a,left,pit - 1);
    QuickSort_dig(a,pit + 1,right);
}
//左右指针法：有序非递减数列 = 左有序 + 右有序
void QuickSort_LR(int* a, int left, int right)
{
    if(left >= right)
    {
        return;
    }

    int index = Getindexmid(a,left,right); //三数取中优化,注意，三数取中后初始位置可能不
                                           //一致
    int key = a[index];                    //优化取key,对应交换需要改变
    _swap(&a[left],&a[index]);             //把初始找的值放到最左

    // int key = a[left]; //key存储对应坑位值,对应交换为_swap(&a[begin],&a[left]); 

    int begin = left;
    int end = right;

    while(begin < end)
    {
        while(a[end] >= key && end > begin)
        {
            end--;
        }
        while(a[begin] <= key && end > begin)
        {
            begin++;
        }
        if(a[begin] > key && a[end] < key)
        {
            _swap(&a[begin],&a[end]);
        }
    }

    _swap(&a[begin],&a[left]);  //相遇后交换key和相遇点

    /**test**/
    // PrintArray_BE(a,left,right); 
    // cout << "left: " << left << " right: " << right << endl;
    /**test**/
    
    QuickSort_LR(a,left,begin - 1);
    QuickSort_LR(a,begin + 1,right);
}
//前后指针法
void QuickSort_FB(int* a, int begin, int end)
{
    if(begin >= end)
    {
        return;
    }

    int index = Getindexmid(a,begin,end); //三数取中优化
    _swap(&a[index],&a[begin]);
    int key = a[begin]; //优化取key  

    int prev = begin;
    int cur = prev + 1;

    while(cur <= end) 
    {
        if(a[cur] < key) 
        {
            prev++;//prev指向最近一个大于key的数
            _swap(&a[prev],&a[cur]);
            cur++;
        }
        else
        {
            cur++;
        }
    }
     _swap(&a[prev],&a[begin]);

    // /**test**/
    // PrintArray_BE(a,begin,end); 
    // cout << "left: " << begin << " right: " << end << endl;
    // /**test**/

     QuickSort_FB(a,begin,prev - 1);
     QuickSort_FB(a,prev + 1,end);
}

//挖坑法：有序非递减数列 = 左有序 + 右有序
int QuickSort_dig_for_NonR(int* a, int left, int right)
{
    int index = Getindexmid(a,left,right);  //三数取中优化
    _swap(&a[left],&a[index]);              //将取中数换至最左
    int pit = left;                         //pit为坑位，存储挖的下标

    int key = a[pit]; //key存储对应坑位值
    int begin = left;
    int end = right;

    while(begin < end)
    {
        //左挖坑，从右向左找小于key的值
        while(a[end] >= key && end > begin)
        {
            end--;
        }
        if(a[end] < key)
        {
            a[begin] = a[end];
            pit = end;
        }
        //从左向右找大于key的值
        while(a[begin] <= key && begin < end)
        {
            begin++;
        }
        if(a[begin] > key)
        {
            a[end] = a[begin];
            pit = begin;
        }    
    }

    a[pit] = key;
    return pit;     //返回当前排序坑位值下标
}

void QuickSortNonR(int* a, int left, int right) //非递归版本的快排,先要实现一个一次
{                                               //返回当前坑位的快排版本
    //1.创建一个栈结构
    _ST* st_plist = nullptr;
    _STInit(&st_plist);

    //2.将left和right作为初始栈元素放入，坑在左先处理右边，故左先进右后进    
    _STPush(st_plist,right);    
    _STPush(st_plist,left);            //按顺序进左右边界
    
    //3.在while（栈非空下）不断分割数组
    while(!_STEmpty(st_plist))  //栈非空，仍有元素需要处理
    {
        //3.1  弹出第一轮，即第一次排序
        int begin = STTop(st_plist);
        _STPop(st_plist);

        int end = STTop(st_plist);
        _STPop(st_plist);

        int pivot = QuickSort_dig_for_NonR(a,begin,end);  //第一轮分割结果

        //3.2  依据第一轮结果继续确定                  逻辑：左大右小的区间无法入栈
        if(pivot + 1 <= end)    //确认右边界不越界
        {
            _STPush(st_plist,end);        //右右边界进入
            _STPush(st_plist,pivot + 1);    //右左边界进入            
        }

        if(begin <= pivot - 1)  //确认左边界不越界
        {
            _STPush(st_plist,pivot - 1);     //左右边界进入
            _STPush(st_plist,begin);          //左左边界进入              
        }
    }     
}

void MergeSortNonR(int* a, int left, int right, int* tmp)
{
    if(left >= right)
    {
        return;
    }
    int mid = (left + right) / 2;

    MergeSortNonR(a,left,mid,tmp);          //拆分左数组
    MergeSortNonR(a,mid + 1,right,tmp);     //拆分右数组

    int begin1 = left;      //拆分后的数组1
    int end1 = mid;
    int begin2 = mid + 1;   //拆分后的数组2
    int end2 = right;
    int tmp_i = 0;          //记录tmp数组填了多少

    while(begin1 <= end1 && begin2 <= end2) //比较本轮数组
    {
        for(int i = begin1;i <= end2;i++)  
        {
            if(begin1 <= end1 && a[begin1] <= a[begin2]) //条件1(begin1 <= end1确保在各自区间内比较)
            {
                tmp[i] = a[begin1];
                begin1++;
                tmp_i = i + 1;   //tmp_i直接代表tmp下一次存入的位置
                continue;        //一轮触发一次比较，比过后跳到下一轮
            }            
            if(begin2 <= end2 && a[begin2] <= a[begin1])  //条件2 
            {
                tmp[i] = a[begin2];
                begin2++;
                tmp_i = i + 1;
                continue;
            }   
        }
    }

    //两数组比较后剩余元素依次填满
    if(begin1 <= end1) //数组1
    {
        while(tmp_i <= end2)
        {
            tmp[tmp_i++] = a[begin1++];
        }
    }
    if(begin2 <= end2)//数组2
    {
        while(tmp_i <= end2)
        {
            tmp[tmp_i++] = a[begin2++];
        }
    }

    //tmp本轮数组分块后返回给a的过程（保证下次比较分块间已经有序）
    for(int j = left;j <= right;j++)
    {
        a[j] = tmp[j];
    }
    /*test*/
    // cout << "left : " << left << " right : " << right <<endl;  
    // PrintArray_BE(a,left,right);
    /*test*/
}

void MergeSort(int* a, int n)
{
    int* tmp = (int *)malloc(sizeof(int) * n);
    MergeSortNonR(a,0,n - 1,tmp);
    // PrintArray(tmp,n);
    free(tmp);
}

KeyNode* Buy_newbucket(bucket_type x)
{
    KeyNode* new_bucket = (KeyNode*)malloc(sizeof(KeyNode));
    new_bucket->num = x;
    new_bucket->next = nullptr;

    return new_bucket;
}

void bucket_sort(int* a,int n,int bucket_size)
{
    // 1.创建桶结构,利用二级指针索引一级桶结点指针，再分配固定头结点确定数量，而后开始链接
         //1.1 创建二级指针
    KeyNode** bucket_arr = (KeyNode**)malloc(sizeof(KeyNode*) * bucket_size);
         //1.2 让二级指针内的头指针初始化,并链接初始头结点
    for(int i =0;i < bucket_size;i++)
    {
        bucket_arr[i] = (KeyNode*)malloc(sizeof(KeyNode));
        bucket_arr[i]->num = 0;
        bucket_arr[i]->next = nullptr;
    }
    // 2.将数组内的值按照桶分类的数据放入桶内
    for(int j = 0;j < n;j++)
    {
        int index = a[j] / 1000;     //待放入桶的下标
            //2.1将该数据插入桶内  ----- 2.1.1 插入为第一个数据桶  
                                      //2.1.2 插入非第一个数据桶
            //2.2创建一个新桶保存数据
        KeyNode* new_bucket =  Buy_newbucket(a[j]);
        
            // 3.每个桶内进行插入排序，使得小桶成为有序
            //3.改进：利用哨兵头结点进行简化
        KeyNode* p_prev = bucket_arr[index];  //bucket_arr[index]视为哨兵头结点
        while(nullptr != p_prev->next && p_prev->next->num <= new_bucket->num)
        {
            p_prev = p_prev->next;
        }

        new_bucket->next = p_prev->next;
        p_prev->next = new_bucket;

        bucket_arr[index]->num++;       //头结点统计数加一
    }

    // 4.合并所有有序桶（有序桶本身就是按照大小分配），按照顺序拷贝回原数组，使得大桶有序
    for(int k = 0;k < n;)
    {
        int bucket_i = k;  //遍历到第几个桶

        while(bucket_i < bucket_size)
        {
            KeyNode* p = bucket_arr[bucket_i];

            if(nullptr != p->next)  //桶内至少有一个元素
            {
                p = p->next;   

                while(nullptr != p)
                {
                    a[k++] = p->num;
                    p = p->next;
                }                             
            }
            bucket_i++;
        }
    }

    //5.释放链表结构
    int bucket_del = 0;
    while(bucket_del < bucket_size)  //挨个释放链表
    {
        KeyNode* del_phead = bucket_arr[bucket_del];
        KeyNode* del_tail = bucket_arr[bucket_del];        
        while(del_phead->num)
        {
            if(del_phead->next->next)
            {
                del_tail = del_phead->next; //使用头删
                del_phead->next = del_phead->next->next;
                
                free(del_tail) ; 
            }
            else  //删到只剩最后一个结点
            {
                del_tail = del_phead->next;
                del_phead->next = nullptr;
                free(del_tail) ;
            }
            del_phead->num--;
        }

        //5.1删除头结点
        bucket_arr[bucket_del] = nullptr;
        free(del_phead);

        bucket_del++;
    }
    //5.2释放整个桶数组
    free(bucket_arr);
    // cout << "delete success" << endl;
}

void CountSort(int* a, int n)
{
    
}