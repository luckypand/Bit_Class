#pragma once
#include<iostream>
#include<deque>

namespace _MyStack
{
    template<typename T,typename Containner = std::deque<T>>
    class _stack
    {
    public:
        void push(const T& x);
        void pop();
        const T& top();
        bool empty();
        size_t size();
    private:
        Containner con;
    };

    template<typename T,typename Containner>
    void _stack<T,Containner>::push(const T& x)
    {
        con.push_back(x);
    }

    template<typename T,typename Containner>
    void _stack<T,Containner>::pop()
    {
        con.pop_back();
    }    

    template<typename T,typename Containner>
    const T& _stack<T,Containner>::top()
    {
        return con.front();
    }

    template<typename T,typename Containner>
    bool _stack<T,Containner>::empty()
    {
        return con.empty();
    }

    template<typename T,typename Containner>
    size_t _stack<T,Containner>::size()
    {
        return con.size();
    }
};