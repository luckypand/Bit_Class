#include "_String.h"

void Mystring::string::swap(string& s)
{
   std::swap(_str,s._str); 
   std::swap(_capacity,s._capacity); 
   std::swap(_size,s._size); 
}

Mystring::string::string(const char* str)
    :_str(nullptr), _capacity(strlen(str)), _size(strlen(str))
{
    _str = new char[_capacity + 1];
    _str = strcpy(_str,str);
}

Mystring::string::string(const string& str)  //string代表命名空间内部的string 
    :_str(nullptr),_capacity(0),_size(0)
{
    string tmp(str._str);
    swap(tmp);
}

Mystring::string& Mystring::string::operator=(string tmp)
{
    swap(tmp);

    return *this;
}

Mystring::string::~string()
{
    delete[] _str;
    _str = nullptr;
    _capacity = _size = 0;
}

const char& Mystring::string::operator[](size_t pos) const
{
    MY_ASSERT(pos < _size,"pos is a unvalid value");

    return *(_str + pos);
}

char& Mystring::string::operator[](size_t pos)
{
    MY_ASSERT(pos < _size,"pos is a unvalid value");

    return *(_str + pos);
}

const size_t& Mystring::string::size() const
{
    return _size;
}

const size_t& Mystring::string::capacity() const
{
    return _capacity;
}

const char*  Mystring::string::str() const
{
    return _str;
}

void Mystring::string::reserve(size_t n)
{
    MY_ASSERT(n > _capacity,"capacity is too small");

    if(n > _capacity)
    {
        char* tmp = new char[n + 1];  //n位有效，第n+1用来放\0
        strcpy(tmp,_str);
        delete[] _str;
        _str = tmp;
        _capacity = n;
    }

}

void Mystring::string::resize(size_t n,char ch)
{
    if(n < _size)   //进行截断
    {
        *(_str + n) = '\0';
        _size = n;
    }
    else  //进行填充
    {
        reserve(n);        //先保证capacity具有足够容量
        while(_size < n)   //挨个添加ch
        {
            _str[_size++] = ch;
        }

        _str[n] = '\0';
    }
}   

const size_t Mystring::string::find(char ch, size_t pos) const
{
    for(size_t i = pos;i < _size;i++)
    {
        if(_str[i] == ch)
        {
            return i;
        }
    }

    return nops;
}

const size_t Mystring::string::find(const char* sub, size_t pos) const
{
    const char* ph = strstr(_str + pos,sub);  //从指定位置开始扫描

    if(ph)
    {
        return ph - _str;
    }

    return nops;
}

void Mystring::string::push_back(char ch)
{
    if(_size == _capacity)
    {
        reserve(_capacity == 0 ? 4 : _capacity * 2); //扩容
    }

    _str[_size] = ch;
    _size++;
    _str[_size] = '\0';
}

void Mystring::string::append(const char* str)
{
    int len = strlen(str);

    reserve(_capacity * 2 + len);

    strcpy(_str + _size,str);
    _size += len;
}

Mystring::string& Mystring::string::operator+=(char ch)
{
    this->push_back(ch);

    return *this;
}

Mystring::string& Mystring::string::operator+=(const char* ch)
{
    this->append(ch);

    return *this;
}

void Mystring::string::insert(size_t pos, char ch) 
{
    MY_ASSERT(pos <= _size,"Wrong pos");

    if(_size == _capacity)
    {
        reserve(_capacity == 0 ? 4 : _capacity * 2); //扩容
    }

    for(size_t i = pos;i < _size;i++) //全部右移一位
    {
        _str[i + 1] = _str[i];
    }

    _str[pos] = ch;
    _size++;    
    _str[_size] = '\0';

}

void Mystring::string::insert(size_t pos, const char* str)
{
    MY_ASSERT(pos <= _size,"Wrong pos");
    int len = strlen(str);

    if(_size + len <= _capacity)
    {
        reserve(_capacity * 2 + len); //扩容
    }

    for(size_t i = pos;i < _size;i++) //全部右移len位
    {
        _str[i + len] = _str[i];
    }

    strcpy(_str + pos,str);
    _size += len;    
    _str[_size] = '\0';
}

void Mystring::string::erase(size_t pos, size_t len)
{
    MY_ASSERT(pos <= _size,"Wrong pos");

    if(pos + len >= _size) //要删的长度超过原string,限制在_size
    {
        len = _size - pos;
    }

    for(size_t i = pos;i < _size;i++)
    {
         //abcdef   ab  ef  abef
         if(i + len < _size)  //要删除的长度在_size内
         {
            _str[i] = _str[i + len];  //左移len个长度            
         }
         else
         {
            _str[i] = '\0';
         }
    }

    _size -= len;
}

bool Mystring::string::operator<(const string& s) const
{
    return strcmp(this->_str,s._str) < 0;
} 

bool Mystring::string::operator==(const string& s) const
{
    return strcmp(this->_str,s._str) == 0;
}

bool Mystring::string::operator<=(const string& s) const
{
    return (*this == s || *this < s);
}

bool Mystring::string::operator>(const string& s) const
{
    return !(*this <= s);
}

bool Mystring::string::operator>=(const string& s) const
{
    return !(*this < s);
}

bool Mystring::string::operator!=(const string& s) const
{
    return !(*this == s);
}

namespace Mystring 
{
    ostream& operator<<(ostream& out, const Mystring::string& s)  //流输出重定向
    {
        out << s.str();  //out << s有误，将会无限递归自身

        return out;
    }

    istream& operator>>(istream& in, Mystring::string& s)  //流输入重定向
    {
        char ch = '\0';
        char buff[129] = {};
        ch = in.get();  //in:Hello  buff:  ch:
        int i = 0;

        while(ch != ' ' && ch != '\n')  //判断空格和回车退出流
        {
            buff[i++] = ch;       //从输入流读到缓冲区

            if(i == 128)
            {
                buff[i] = '\0'; //缓冲区已满，先送走一批
                s += buff;      //缓冲区到字符串
                i = 0;
            }

            ch = in.get();
        }

        if(i != 0)  //缓冲区还剩下的部分
        {
            buff[i] = '\0';
            s += buff;
            //;  //调用原std::>>
        }    

        return in;
    }    
}

const size_t Mystring::string::nops = -1;