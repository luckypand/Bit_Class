#include"_Date.h"

int Date::GetMonthDay(int year, int month)
{
    const static int monthArray[13] = {0,31,28,31,30,31,30,31,31,30,31\
    ,30,31};//使用一个占位数，使得月份直观对应下标

    if(month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))//判断闰年月
    {
        return 29;
    }

    return monthArray[month];
}

Date::Date(int year,int month,int day)
    :_year(year),_month(month),_day(day)
{
    if(year <= 0 || (month <= 0 || month > 12) || day <= 0)
    {
        MY_ASSERT(0,"Date initialize error");
    }
}

void Date::Print() const
{
    cout << "Year : " << _year << " Month : " << _month << " day : " << _day << endl;
}

bool Date::operator<(const Date& d)
{
    if(_year < d._year)  //先比较年，年相同,比较月
    {
        return true;
    }
    else if(_year == d._year && _month < d._month) //年相同,比较月
    {
        return true;
    }
    else if(_year == d._year && _month == d._month && _day < d._day)//年月相同,比较日
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool Date::operator==(const Date& d)
{
    return _year == d._year && _month == d._month && _day == d._day;
}

bool Date::operator<=(const Date& d)
{
    return (*this < d) | (*this == d);
}

bool Date::operator>(const Date& d)
{
    return !(*this <= d);
}

bool Date::operator>=(const Date& d)
{
    return (*this > d) | (*this == d);
}

bool Date::operator!=(const Date& d)
{
    return !(*this == d);
}

Date& Date::operator+=(int day) //修改的是自身，所以返回Date类型
{
    //面对传入的形参，永远先判断数据的合理性
    if(day < 0)
    {
        return *this;
    }

    _day += day;

    while(_day > GetMonthDay(_year,_month)) //日期相加溢出
    {
        _day -= GetMonthDay(_year,_month); 
        _month++;
        if(_month > 12)
        {
            _month %= 12;
            _year++;
        }
    }

    return *this;
}

Date Date::operator+(int day) //加法用来进行运算
{
    if(day < 0)
    {
        MY_ASSERT(0,"day is a error value");
    }

    Date tmp(this->_year,this->_month,this->_day);
    tmp += day;

    return tmp;   
}

Date& Date::operator-=(int day)
{
    //面对传入的形参，永远先判断数据的合理性
    if(day < 0)
    {
        MY_ASSERT(0,"day is a error value");
    }

    _day -= day;

    while(_day <= 0) //日期相减溢出 
    {                
        _day += GetMonthDay(_year,_month);
        _month--;
        if(_month == 0)
        {
            _month = 12;
            _year--;
        }
    }

    return *this;
}

Date Date::operator-(int day)
{
    if(day < 0)
    {
        MY_ASSERT(0,"day is a error value");
    }

    Date tmp(this->_year,this->_month,this->_day);
    tmp -= day;

    return tmp;       
}

Date& Date::operator++() //++d1
{
    *this += 1;

    return *this;
}

Date Date::operator++(int) //d1++
{
    Date tmp(*this);
    *this += 1;

    return tmp;
}   

Date& Date::operator--()
{
    *this -= 1;

    return *this;    
}

Date Date::operator--(int)
{
    Date tmp(*this);
    *this -= 1;

    return tmp;    
}

int Date::operator-(const Date& d) //类之间的减法重载
{
    Date max = *this;
    Date min = d;
    int flag = 1;
    int day_err = 0;

    if(*this < d)
    {
        max = d;
        min = *this;
        flag = -1;
    }

    while(max != min)
    {
        min++;
        day_err++;
    }    

    return day_err * flag;
}
