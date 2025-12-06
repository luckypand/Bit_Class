#include <iostream>
#include <vector>
using namespace std;

//leetcode203:移除元素

class ListNode { //迭代的方法
public:
    int val;
    ListNode* next;
    ListNode(int x,ListNode* next): val(x),next(next){};
    ListNode(int x) : val(x), next(nullptr ) {}
};

class Solution {
public:
    ListNode* removeElements(ListNode* head, int val) {
        ListNode* cur = head;
        ListNode* prev = head;

        if(head == nullptr)
        {
            return nullptr;
        }
        //处理头节点  //方法2：添加一个哑节点指向头，防止出现头删除的情况
        while(head != nullptr && head->val == val)
        {
            head = head->next;
        }

        cur = head;
        prev = head;          

        while(cur != nullptr)
        {
            if(cur->val == val)
            {
                prev->next = cur->next;
                delete cur;
                cur = prev->next;
            }   
            else
            {
                prev = cur;
                cur = cur->next;                
            }
        }
        return head;
    }

    void Print(ListNode* head)
    {
        ListNode* cur = head;
        while(cur != nullptr)
        {
            cout << cur->val << " ";
            cur = cur->next;
        }
        cout << endl;
    }
};

class Solution_2 { //哑节点的方法
public:
    ListNode* removeElements(ListNode* head, int val)
    {
        ListNode* dummyNode = new ListNode(0,head);
        ListNode* cur = dummyNode;

        while(cur->next != nullptr)
        {
            if(cur->next->val == val)
            {
                ListNode* del = cur->next;
                cur->next = cur->next->next;
                free(del);
            }
            else
            {
                cur = cur->next;
            }
        }

        return dummyNode->next;
    }
};


int main()
{
    Solution s;
    //[1,2,6,3,4,5,6]  val = 6
    ListNode* n1 = new ListNode(7);
    ListNode* n2 = new ListNode(7);
    ListNode* n3 = new ListNode(7);
    ListNode* n4 = new ListNode(7);
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    ListNode* res = s.removeElements(n1, 7);

    s.Print(res);    

    std::cin.get();
}