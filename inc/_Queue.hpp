#pragma once
#include<iostream>
#include<deque>

namespace _MyQueue
{
    template<typename T,typename Containner = std::deque<T>>
    class _Queue
    {
    public:
        void push(const T& x);
        void pop();
        const T& front();
        const T& back();
        bool empty();
        size_t size();
    private:
        Containner con;
    };

    template<typename T,typename Containner>
    void _Queue<T,Containner>::push(const T& x)
    {
        con.push_back(x);
    }

    template<typename T,typename Containner>
    void _Queue<T,Containner>::pop()
    {
        con.pop_front();
    }    

    template<typename T,typename Containner>
    const T& _Queue<T,Containner>::front()
    {
        return con.front();
    }

    template<typename T,typename Containner>
    const T& _Queue<T,Containner>::back()
    {
        return con.back();
    }    

    template<typename T,typename Containner>
    bool _Queue<T,Containner>::empty()
    {
        return con.empty();
    }

    template<typename T,typename Containner>
    size_t _Queue<T,Containner>::size()
    {
        return con.size();
    }
};