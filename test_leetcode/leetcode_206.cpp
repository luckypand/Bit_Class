//206. 反转链表

//方法一：三指针逆接
// 1.头结点next记得置空
// 2.边缘条件：单结点，空结点

//方法二：递归


#include <iostream>
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

//方法一：三指针逆接
// class Solution {
// public:
//     ListNode* reverseList(ListNode* head) {
//         ListNode* pre = head;
//         if(nullptr == head)
//         {
//             return nullptr;
//         }        

//         ListNode* cur = head->next;
//         if(nullptr == cur)
//         {
//             return head;
//         }

//         ListNode* next = cur->next;        
//         pre->next = nullptr;

//         while(nullptr != next)
//         {
//             cur->next = pre;
//             pre = cur;
//             cur = next;
//             next = next->next;
//         }

//         cur->next = pre;
//         return cur;
//     }
// };

//方法二：递归 (version1)
class Solution {
public:
    ListNode* end;
    ListNode* start;
    static int count;

    ListNode* reverseList(ListNode* head) 
    {
        count++;
        if(count == 1)//记录进入递归前的头结点
        {
            start = head;            
        }

        if(nullptr == head || nullptr == head->next)
        {
            end = head;
            return head;
        }

        reverseList(head->next);
        head->next->next = head;

        if(head == start) //回退到原本的头结点了
        {
            start->next = nullptr;
        }
        
        return end;
    }
};
int Solution::count = 0;

//方法二：递归 (version2)
class Solution_ {
    ListNode* reverseList(ListNode* head) 
    {
        if(!head || !head->next) //递归出口点
        {
            return head;
        }
        ListNode* reverse_head = reverseList(head->next);//递归入口点,记录最后一次的尾
        head->next->next = head;
        head->next = nullptr;

        return reverse_head;
    }
};


int main()
{
    Solution s;
    ListNode* n1 = new ListNode(1);
    ListNode* n2 = new ListNode(2);
    // ListNode* n3 = new ListNode(3);
    // ListNode* n4 = new ListNode(4);
    // ListNode* n5 = new ListNode(5);

    n1->next = n2;
    // n2->next = n3;
    // n3->next = n4;
    // n4->next = n5;

    ListNode* newHead = s.reverseList(n1);
    while(nullptr != newHead)
    {
        std::cout << newHead->val << " ";
        newHead = newHead->next;
    }
    std::cout << std::endl;
    std::cin.get();

    return 0;
}