#include <iostream>
#include <vector>
using namespace std;

//leetcode876:寻找链表中间结点

class ListNode { //迭代的方法
public:
    int val;
    ListNode* next;
    ListNode(int x,ListNode* next): val(x),next(next){};
    ListNode(int x) : val(x), next(nullptr ) {}
};

//法1：单步指针和两步指针，区分最后奇偶
class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        if(head == nullptr) //0个结点
        {
            return nullptr;
        }
        if(head->next == nullptr) //1个结点
        {
            return head;
        }

        ListNode* fast = head;
        ListNode* slow = head;

        // while(fast->next != nullptr  && fast->next->next != nullptr) //2个及以上结点时
        // {
        //     fast = fast->next->next;
        //     slow = slow->next;
        // }

        // if(fast->next == nullptr)//若为奇数个，快指针停在最后一个,慢指针刚好
        // {
        //     return slow;
        // }

        // return slow->next;  //否则慢指针多动一个

        //合并写法
        while(fast != nullptr && fast->next != nullptr)
        {
            fast = fast->next->next;
            slow = slow->next;
        }

        return slow;

    }
};

//法2：使用数组记录下遍历过后的指针直接返回

class Solution_2
{
public:
    ListNode* middleNode(ListNode* head)
    {
        vector<ListNode*> A = {head};

        while(A.back()->next != nullptr)
        {
            A.push_back(A.back()->next);
        }

        return A[A.size()/2];
    }
};

//法3：使用单指针遍历两次链表返回中间值

class Solution_3
{
public:
    ListNode* middleNode(ListNode* head)
    {
        int count = 0;
        int n = 0;

        ListNode* cur = head;

        while(cur->next != nullptr)
        {
            cur = cur->next;
            count++;  //记录结点数
        }

        cur = head;

        while(n < count/2)
        {
            cur = cur->next;
        }

        return cur;
    }
};

int main()
{
    Solution s;

    std::cin.get();
}