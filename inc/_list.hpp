#pragma once
#include <iostream>
#include <functional>
#include <utility>

using namespace std;

namespace Mylist
{
    //双向链表结构
    template<typename T>
    struct List_Node  //使用struct默认public
    {
        T _data;
        List_Node<T>* _prev;
        List_Node<T>* _next;

        List_Node(const T& val = T()) //模板构造
            :_data(val)
            ,_prev(nullptr)
            ,_next(nullptr)
        {

        }
    };

    //迭代器模板结构 <Node,const T&,const T*>
    template<typename T,typename ref,typename ptr>
    struct __list_iterator
    {
        typedef List_Node<T> _Node;
        typedef __list_iterator<T,ref,ptr> _self; 
        _Node* _node;

        __list_iterator(_Node* _node)
            :_node(_node)
        {
            
        }

        //前置++
        _self& operator++()
        {
            _node = _node->_next;
            return *this;
        }

        //前置--
        _self& operator--()
        {
            _node = _node->_prev;
            return *this;
        }

        //后置++
        _self operator++(int)
        {
            _self tmp(*this);//通过隐式调用，而不是走我自己写的拷贝构造
            _node = _node->_next;

            return tmp;
        }

        //后置--
        _self operator--(int)
        {
            _self tmp(*this);
            _node = _node->_prev;

            return tmp;
        }

        //重载解引用
        ref operator*()
        {
            return _node->_data;
        }

        //重载箭头指针
        ptr operator->()
        {
            return &_node->_data;
        }

        //重载!=
        bool operator!=(const _self& s)
        {
            return _node != s._node;
        }

        //重载==
        bool operator==(const _self& s)
        {
            return _node == s._node;
        }        
    };

    template<typename T>
    class _list
    {
    public:    
        typedef List_Node<T> Node;
        typedef __list_iterator<T,T&,T*> iterator;
        typedef __list_iterator<T,const T&,const T*> const_iterator;
        
        iterator begin()
        {
            return _head->_next;
        }

        iterator end()
        {
            return _head;
        }

        const_iterator begin() const
        {
            return (const_iterator)(_head->_next); //即将_head->_next作为迭代器类
        }                                          //的成员传入，使其能初始化

        const_iterator end() const
        {
            return (const_iterator)(_head);
        }        

        _list();                                              //默认构造函数
        _list(const _list& list);                             //拷贝构造函数
        _list& operator=(_list tmp);                          //拷贝赋值（友元形式）
        ~_list();                                              //析构函数
        void swap(_list& list);                               //内置swap
        void clear();                                         //清空除空头结点外其他结点
        iterator insert(iterator pos,const T& val);           //核心原语插入
        iterator erase(iterator pos);                         //核心原语删除
        void push_back(const T& val);                         //尾插
        void push_front(const T& val);                        //头插
        void pop_back();                                      //尾删
        void pop_front();                                     //头删
        void sort();                                          //默认升序排序
        template<class Compare>
        void sort(Compare comp);                              //自定义比较器排序

    private:
        Node* _head;
        size_t size;
    };

    template<typename T>
    _list<T>::_list()//普通构造
        :_head(new Node)
        ,size(0)
    {
        _head->_next = _head;
        _head->_prev = _head;
    }

    template<typename T>
    _list<T>::_list(const _list& list)//拷贝构造
        :_head(new Node)
        ,size(0)
    {
        _head->_next = _head;
        _head->_prev = _head;//先进行空构造

        iterator it= list.begin();
        while(it != list.end())
        {
            push_back(*it);
        }
    }

    template<typename T>
    void _list<T>::swap(_list& list)//交换
    {
        Node* tmp = _head;
        size_t tmp_size = size;

        _head = list._head;
        size = list.size;

        list._head = tmp;
        list.size = tmp_size;
    }

    template<typename T>
    _list<T>& _list<T>::operator=(_list tmp)
    {
        swap(tmp);
        return *this;
    }

    template<typename T>
    _list<T>::~_list()//析构
    {
        clear();//清空除了头结点外的其他结点

        delete _head;
        size = 0;
        cout << "_list delete" << endl;
    }

    template<typename T>//typename告知编译器_list<T,ref,ptr>::iterator为类型
    typename _list<T>::iterator _list<T>::insert(iterator pos,const T& val)
    {//insert的逻辑，应该将新结点插入在pos之前
        Node* newnode = new Node(val);
        Node* next = pos._node; //cur指向此时pos的结点
        Node* prev = next->_prev;

        newnode->_next = next;
        newnode->_prev = prev;
        prev->_next = newnode;
        next->_prev = newnode;
        
        ++size;
        return iterator(newnode);
    }
//尾插    prev_node   newnode   _head   
//        prev        newnode   next
    template<typename T>
    typename _list<T>::iterator _list<T>::erase(iterator pos)
    {
        Node* cur = pos._node;
        Node* prev = cur->_prev;
        Node* next = cur->_next;

        prev->_next = next;
        next->_prev = prev;

        delete cur;
        --size;

        return iterator(prev->_next); //指向删除后的下一个元素
    }
//尾插    prev_node   cur_node   next_node   
//        prev        pos        next
    template<typename T>
    void _list<T>::clear()
    {
        iterator it = this->begin(); //相当于头删
        while(it != this->end())
        {
            it = erase(it); //此处利用迭代器返回，而不是it++(因为it已经被释放)
        }
    }

    template<typename T>
    void _list<T>::push_back(const T& val)
    {
        insert(end(),val);
    }

    template<typename T>
    void _list<T>::push_front(const T& val)
    {
        insert(begin(),val);
    }            

    template<typename T>   
    void _list<T>::pop_back()
    {
        erase(end());
    }                
            
    template<typename T>       
    void _list<T>::pop_front()
    {
        erase(begin());
    }                      

    template<typename T>
    void _list<T>::sort()//默认按照从大到小排序
    {
        sort(std::less<T>());
    }

    template<typename T>
    template<typename conmpare>
    void _list<T>::sort(conmpare comp)//给定仿函数逻辑进行排序
    {
        if(size < 2)
        {
            return;
        }

        for(Node* cur = _head->_next;cur != _head;cur = cur->_next)
        {
            Node* best = cur;
            for(Node* next = cur->_next;next != _head;next = next->_next)
            {
                if(comp(next->_data,best->_data))//进行比较逻辑,执行该行代表逻辑判断为真
                {
                    best = next;//选出当前最大
                }
            }
            if(best != cur)//本身就符合比较逻辑
            {
                std::swap(best->_data,cur->_data);
            }
        }
    }


    template<typename Container> //Container例如_list
	void print_container(const Container& con) //泛型容器打印
    {
        typename Container::const_iterator it = con.begin();
        while(it != con.end())
        {
            cout << *it << " ";
            it++;
        }
        cout << endl;
    }
}