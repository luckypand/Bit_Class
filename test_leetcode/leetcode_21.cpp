// 21. 合并两个有序链表

//方法一：双指针比较，开新空间入数据

//方法二：原链表合并
// 核心逻辑
// (头结点单独处理,使用prev记录当前合并结点的位置，头结点的li指向下一个)
// 1.找到l1，l2此时更小的结点lmin
// 2.prev->next = min(合并后链表指向更小值)
// 3.li = min->next（更小值进行更新后比较）
// 4.prev = prev->next（合并值更新）

//方法三：哨兵结点下的原链表合并

//方法四：递归

#include <iostream>
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

//方法一：双指针比较，开新空间入数据
class Solution {
public:
    ListNode* BuyNode()
    {
        ListNode* newnode = new ListNode;
        newnode->next = nullptr;
        newnode->val = 0;

        return newnode;
    }
    
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {

        if(!list1 && !list2)
        {
            return nullptr;
        }

        ListNode* head = BuyNode();
        ListNode* newnode = head;
        ListNode* tmp = nullptr;

        while(list1 && list2)
        {
            if(list1->val >= list2->val)
            {
                newnode->val = list2->val;
                list2 = list2->next;
                tmp = BuyNode();
                newnode->next = tmp;
                newnode = newnode->next;
            }
            else
            {
                newnode->val = list1->val;
                list1 = list1->next;
                tmp = BuyNode();
                newnode->next = tmp;  
                newnode = newnode->next;             
            }
        }

            while(list1)  //list1剩下了
            {
                newnode->val = list1->val;
                list1 = list1->next;

                if(list1)
                {
                    tmp = BuyNode();
                    newnode->next = tmp;
                    newnode = newnode->next;                      
                }
                
            }

            while(list2)  //list2剩下了
            {
                newnode->val = list2->val;
                list2 = list2->next;

                if(list2)
                {
                    tmp = BuyNode();
                    newnode->next = tmp;
                    newnode = newnode->next;                     
                }
            }

            return head;
    }
};

//方法二：原链表合并
class Solution_2{
public:
    ListNode* Compare_min(ListNode* n1,ListNode* n2)
    {
        ListNode* min = (n1 && n2) ? ((n1->val >= n2->val) ? n2 : n1) : (( n1 == nullptr) ? n2 : n1);//同时进行链表为空检测
        return min;
    }

    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
    {
        if(!list1 && !list2)
        {
            return nullptr;
        }

        ListNode* head = Compare_min(list1,list2);
        ListNode* prev = head;

        if(head == list1)
        {
            list1 = list1->next;
        }
        else
        {
            list2 = list2->next;
        }

        while(list1 && list2)
        {
            ListNode* min = Compare_min(list1,list2);
            prev->next = min;

            if(min == list1)
            {
                list1 = min->next;
            }
            else
            {
                list2 = min->next;
            }
            prev = prev->next;
        }

        while(list1)
        {
            prev->next = list1;  //剩余部分链接一次就可
            break;
        }

        while(list2)
        {
            prev->next = list2;
            break;
        }

        return head;
    }
};

//方法三：哨兵结点下的原链表合并
class Solution_3{
public:
    ListNode* Compare_min(ListNode* n1,ListNode* n2)
    {
        ListNode* min = (n1 && n2) ? ((n1->val >= n2->val) ? n2 : n1) : (( n1 == nullptr) ? n2 : n1);//同时进行链表为空检测
        return min;
    }

    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
    {
        ListNode* Dummy_Node = new ListNode(-1); //头哑结点
        ListNode* cur = Dummy_Node;

        while(list1 && list2)
        {
            ListNode* min = Compare_min(list1,list2);
            cur->next = min;

            if(min == list1)
            {
                list1 = list1->next;
            }
            else
            {
                list2 = list2->next;
            }
            cur = cur->next;
        }

        while(list1)
        {
            cur->next = list1;  //剩余部分链接一次就可
            break;
        }

        while(list2)
        {
            cur->next = list2;
            break;
        }

        return Dummy_Node->next;
    }
};

//方法四：递归
// 1.弹出递归（其中一个为空）
// 2.前面的链上递归处理后的头
// 3.递归处理后续（传入更小值）

class Solution_4{
public:
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)
    {
        if(!list2 && !list1)
        {
            return nullptr;
        }

        if(!list1 && list2) //1
        {
            return  list2;
        }
        else if(list1 && !list2) //2
        {
            return  list1;
        }
        
        if(list1->val >= list2->val) //3
        {
            list2->next = mergeTwoLists(list1,list2->next); //(1),(2)
            return list2;
        }

        else if(list1->val <= list2->val) //4
        {
            list1->next = mergeTwoLists(list1->next,list2);
            return list1;
        } 

        return nullptr;  
    }
};

int main()
{
    Solution_4 s;
    ListNode* n1 = new ListNode(1);
    ListNode* n2 = new ListNode(2);
    ListNode* n3 = new ListNode(4);

    n1->next = n2;
    n2->next = n3;

    ListNode* m1 = new ListNode(1);
    ListNode* m2 = new ListNode(3);
    ListNode* m3 = new ListNode(4);

    m1->next = m2;
    m2->next = m3;

    ListNode* newHead = s.mergeTwoLists(n1, m1);
    while(nullptr != newHead)
    {
        std::cout << newHead->val << " ";
        newHead = newHead->next;
    }
    std::cout << std::endl;
    std::cin.get();

    return 0;
}