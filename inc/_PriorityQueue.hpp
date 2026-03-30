#pragma once
#include<vector>
#include<iostream>

namespace MyPriorityQueue
{
    template<typename T,typename Container = std::vector<T>,typename Compare = std::less<T>>
    class PriorityQueue
    {
    public:
        PriorityQueue();
        template<typename Iterator>
        PriorityQueue(Iterator first,Iterator last);//初始化一个二叉树
        void Adjust_Up(int child);
        void Adjust_Down(int parent);
        const T& top();
        void push(const T& x);
        void pop();
        bool empty();
        size_t size();
    private:
        Container _con;
    };

    template<typename T,typename Container,typename Compare>
    PriorityQueue<T,Container,Compare>::PriorityQueue()
    {

    }

    template<typename T,typename Container,typename Compare>   
    template<typename Iterator>   
    PriorityQueue<T,Container,Compare>::PriorityQueue(Iterator first,Iterator last)
        :_con(first,last)//将默认vector进行初始化
    {
        for(int i = (_con.size() - 1 - 1) / 2;i > 0;i--)//向下进行建堆
        {
            Adjust_Down(i);//从最后一个父节点开始进行调整
        }
    } 

    template<typename T,typename Container,typename Compare>  
    void PriorityQueue<T,Container,Compare>::Adjust_Up(int child)
    {
        int parent = (child - 1) / 2;
        while(child > 0)
        {
            if(Compare(_con[child],_con[parent]))//触发比较逻辑
            {
                std::swap(_con[child],_con[parent]);//交换触发比较的父子
                child = parent;
                parent =  (child - 1) / 2; 
            }
            else
            {
                break;
            }
        }
    }

    template<typename T,typename Container,typename Compare>  
    void PriorityQueue<T,Container,Compare>::Adjust_Down(int parent)
    {
        Compare com;
        int child = parent * 2 + 1;//默认选择左结点
        while(child < _con.size())
        {
            if(child + 1 < _con.size() && com(_con[child],_con[child + 1]))
            {//向下调整要保证左右结点都在范围且选择触发比较的左右结点比较
                child++;//触发选择右结点
            }
            if(com(_con[child],_con[parent]))
            {
                std::swap(_con[child],_con[parent]);//交换触发比较的父子
                parent = child;
                child = parent * 2 + 1; 
            }
            else
            {
                break;
            }
        }
    }

    template<typename T,typename Container,typename Compare> 
    void PriorityQueue<T,Container,Compare>::push(const T& x)
    {
        _con.push_back(x);//vector的插入,向上进行排序
        Adjust_Up(_con.size() - 1);//向上调整最新插入的元素
    }

    template<typename T,typename Container,typename Compare> 
    const T& PriorityQueue<T,Container,Compare>::top()
    {
        return _con[0];
    }
    
    template<typename T,typename Container,typename Compare> 
    void PriorityQueue<T,Container,Compare>::pop()
    {
        std::swap(_con[0],_con[_con.size() - 1]);//交换首尾
        _con.pop_back();
        Adjust_Down(0);
    }

    template<typename T,typename Container,typename Compare> 
    bool PriorityQueue<T,Container,Compare>::empty()
    {
        return _con.empty();
    }
    template<typename T,typename Container,typename Compare> 
    size_t PriorityQueue<T,Container,Compare>::size()
    {
        return _con.size();
    }
};

// swap(_con[child], _con[parent]);
// child = parent;
// parent = (child - 1) / 2;
//     p
//     0
//    / \
//   1   2