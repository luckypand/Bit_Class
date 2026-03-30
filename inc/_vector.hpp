#pragma once
#include<iostream>

#ifdef DEBUG
#define MY_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            std::cerr << "Assertion failed: " << #condition << std::endl; \
            std::cerr << "Message: " << message << std::endl; \
            std::cerr << "File: " << __FILE__ << " Line: " << __LINE__ \
                      << " Function: " << __func__ << std::endl; \
            std::cout << "按回车键继续..." << std::endl; \
            std::cin.get(); \
            std::abort(); \
        } \
    } while(0)
#else
#define MY_ASSERT(condition, message) ((void)0)
#endif
using namespace std;

namespace Myvector
{
    template<typename T>
    class vector
    {
    public:
        typedef T* iterator;
        typedef const T* const_iterator;

        //vector常见的几种构造方式 
        //vector(v.begin(),v.end()),vector<string>(3),vector<string>(3,"hello")
        iterator begin()
        {
            return _start;
        }

        const_iterator begin() const
        {
            return _start;
        }

        iterator end()
        {
            return _finish;
        }

        const_iterator end() const
        {
            return _finish;
        }

        vector();                                //构造函数
        vector(const vector<T>& v);              //拷贝构造
        vector(size_t n,const T& val = T());     //构造函数vector<string>(3)                              
        vector(int n,const T& val = T());        //构造函数
        template<typename InputIterator>
        vector(InputIterator begin,InputIterator end);//迭代器构造
        ~vector();                               //析构函数

        vector<T>& operator=(vector<T> tmp);     //拷贝赋值
        T& operator[](size_t pos);               //可读可写
        const T& operator[](size_t pos) const;   //只读

        const size_t capacity() const;          //返回容量
        const size_t size() const;              //返回使用空间

        void swap(vector<T>& v);                 //交换类值
        void reserve(size_t n);                  //重载容量
        void resize(size_t n,const T& val = T());//重载使用空间
        void insert(iterator pos,const T& x);
        void push_back(const T& val);
        void erase(iterator pos);

    private:
        iterator _start = nullptr;
        iterator _finish = nullptr;
        iterator _endofstorage = nullptr;
    };

    template<typename T>
    vector<T>::vector()  //构造函数
        :_start(nullptr),_finish(nullptr),_endofstorage(nullptr)
    {
        // 不分配空间，保持空状态
    }

    template<typename T>
    vector<T>::vector(const vector<T>& v)  //拷贝构造,const可以使得其绑定到临时对象 
        :_start(nullptr),_finish(nullptr),_endofstorage(nullptr)
    {
        reserve(v.capacity());//先开空间

        for(const auto &e : v) //for auto默认调用begin()和end()
        {
            push_back(e);
        }
    }

    template<typename T>
    vector<T>::vector(size_t n,const T& val)//意即n为开辟的空间，val通过声明的临时函数
        :_start(nullptr),_finish(nullptr),_endofstorage(nullptr)//作为缺省传参，使得新开辟的空间也能被指定的变量类型先填充
    {
        reserve(n);//先开空间
        for(size_t i = 0;i < n;i++)
        {
            push_back(val);
        }
    }

    template<typename T>
    vector<T>::vector(int n,const T& val)
        :vector(static_cast<size_t>(n),val)//委托函数在此处实现
    {
        MY_ASSERT(n >= 0,"This is a invalid capacity");

        //vector(static_cast<size_t>(n),val);  //委托函数在此处实现，只是临时类
    }

    template<typename T>                           //注意此处为类模版参数，编译器希望先看到
    template<typename InputIterator>               //迭代器构造 ，此处为成员函数模板参数，不能作为合并声明
    //template<typename T,typename InputIterator>  //错误写法，编译器认为是有两个函数模版参数的函数
    vector<T>::vector(InputIterator begin,InputIterator end)
        :_start(nullptr),_finish(nullptr),_endofstorage(nullptr)
    {
        while(begin != end)
        {
            push_back(*begin);
            begin++;
        }
    }

    template<typename T>
    const size_t Myvector::vector<T>::capacity() const
    {
        return _start ?static_cast<size_t>(_endofstorage - _start) : 0;
    }

    template<typename T>
    const size_t Myvector::vector<T>::size() const
    {
        return _start ?static_cast<size_t>(_finish - _start) : 0; //指针运算，编译器自动将结果 /sizeof(T)
    }

    template<typename T>
    void Myvector::vector<T>::swap(vector<T>& tmp)
    {
        std::swap(_start,tmp._start);
        std::swap(_finish,tmp._finish);
        std::swap(_endofstorage,tmp._endofstorage);
    }

    template<typename T>
    vector<T>::~vector()
    {
        delete[] _start; //因为_start始终使用数组管理资源
        _start = _finish = _endofstorage = nullptr;
    }

    template<typename T>
    vector<T>& vector<T>::operator=(vector<T> tmp) //拷贝赋值参数为vector<T> tmp
    {
        swap(tmp);
        return *this;
    }

    template<typename T>
    T& vector<T>::operator[](size_t pos)
    {
        MY_ASSERT(pos > this->size(),"Wrong pos");

        return *(_start + pos);
    }

    template<typename T>
    const T& vector<T>::operator[](size_t pos) const
    {
        MY_ASSERT(pos > this->size(),"Wrong pos");

        return *(_start + pos);
    }    
    
    template<typename T>
    void vector<T>::reserve(size_t n)
    {
        if(n <= capacity())
        {
            return;
        }
        else
        {
            //重新开辟空间
            T* tmp = new T[n];
            size_t sz = size();
            int i = 0;

            if(_start) //防止出现第一次扩容调用的情况
            {
                while(i < (int)size()) //拷贝原数据到新空间
                {
                    tmp[i] = _start[i];
                    i++;
                }          

                delete[] _start;      
            }

            _start = tmp;
            _finish = tmp + sz;
            // _finish = tmp + size();  //在这里取size()会造成错位!
            _endofstorage = tmp + n;
        }
    }

    template<typename T>
    void vector<T>::resize(size_t n,const T& val)
    {
        if(n <= size())
        {
            _finish = _start + n;
        }
        else if(n <= capacity())
        {
            for(int i = (int)size();i < (int)n;i++)
            {
                _start[i] = val;
            }
            _finish = _start + n;
        }
        else//使用的空间大于容量
        {
            reserve(n);        //先申请新空间,自动先拷贝原类大小的数据

            while(_finish < _start + n)            //拷贝剩余数据
            {
                *_finish = val;
                ++_finish;
            }
        }
    }

    template<typename T>
    void vector<T>::insert(iterator pos,const T& x)
    {
        MY_ASSERT(pos <= _finish,"pos is error");
        MY_ASSERT(pos >= _start,"pos is error");

        if(_finish == _endofstorage)   //空间满了或者还没开辟过
        {
            size_t len = pos - _start;
            reserve(capacity() == 0 ? 4 : capacity() * 2);
            //有问题，扩容后地址全部改变，pos插入位置需要更新！
            //即记录相对插入位置
            pos = _start + len;
        }

        iterator mov = _finish; 
        while(mov != pos)     //从末位开始进行右移，否则覆盖之前值
        {
            *mov = *(mov - 1); //灵活使用左右移，防止越界
            mov--;    // 1 3 4 2 6
        }             //     0 

        *pos = x;  //先右移再插入
        _finish++;
    }
    
    template<typename T>
    void vector<T>::push_back(const T& val)
    {
        insert(end(),val);
    }
    
    template<typename T>
    void vector<T>::erase(iterator pos) 
    {
        MY_ASSERT(pos < _finish,"pos is error");
        MY_ASSERT(pos >= _start,"pos is error");

        if(!size()) //没有空间了
        {
            return;
        }
        //先左移再删除
        iterator mov = pos + 1;      //  pos = 1
        while(mov != _finish)       // 1  2  3  4
        {                           // 1  3  4
            *(mov - 1) = *mov;
            mov++;
        }

        _finish--;
    }
}

//对应注意点
// 1.注意reserve使用memcpy造成的浅拷贝问题(核心是因为vector内不一定只是单纯的数据
// ，有可能储存的是复杂的类，也有可能是指针)
// 2.插入位置要注意扩容后指针改变