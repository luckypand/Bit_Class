#pragma once
#include"_vector.hpp"
#include"_list.hpp"
#include<iostream>

namespace MyReverseIterator
{
    template<typename Iterator,typename ref,typename ptr>
    class ReverseIterator
    {
    public:
        typedef ReverseIterator<Iterator,ref,ptr> Self;
        ReverseIterator(Iterator it);
        Self& operator++();
        Self& operator--();
        ptr operator->();
        ref operator*();
        bool operator!=(const Self& it);
        bool operator==(const Self& it);
    private:
        Iterator _it;
    };

    template<typename Iterator,typename ref,typename ptr>
    ReverseIterator<Iterator,ref,ptr>::ReverseIterator(Iterator it)
        :_it(it)
    {

    }

    template<typename Iterator,typename ref,typename ptr>   
    MyReverseIterator::ReverseIterator<Iterator,ref,ptr>::Self& ReverseIterator<Iterator,ref,ptr>::operator++()
    {
        _it++;
        return *this;         
    }

    template<typename Iterator,typename ref,typename ptr>   
    MyReverseIterator::ReverseIterator<Iterator,ref,ptr>::Self& ReverseIterator<Iterator,ref,ptr>::operator--()
    {
        _it--;
        return *this;
    }
    
    template<typename Iterator,typename ref,typename ptr>       
    ptr ReverseIterator<Iterator,ref,ptr>::operator->() //取内部成员的地址
    {
        return &(operator*());
    }

    template<typename Iterator,typename ref,typename ptr>  
    ref ReverseIterator<Iterator,ref,ptr>::operator*()
    {
        Iterator cur = _it;
        return *(--cur);        
    }

    template<typename Iterator,typename ref,typename ptr> 
    bool ReverseIterator<Iterator,ref,ptr>::operator!=(const Self& it)    
    {
        return _it != it;
    }

    template<typename Iterator,typename ref,typename ptr> 
    bool ReverseIterator<Iterator,ref,ptr>::operator==(const Self& it)    
    {
        return _it == it;
    }    
};

