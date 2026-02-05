#pragma once
#include <iostream>
#include <cstdlib> 
#include <cassert>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
using namespace std;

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

typedef int _STDatatype;
typedef struct _Stack
{
    _STDatatype* a;
    int top;
    int capacity;
}_ST;

void _STInit(_ST** pst);
void _STDestroy(_ST** pst);
void _STPush(_ST* pst, _STDatatype x);
void _STPrint(_ST* pst);
void _STPop(_ST* pst);
_STDatatype STTop(_ST* pst);
bool _STEmpty(_ST* pst);
int _STSize(_ST* pst);

// void STInit(ST* pst);
// void STDestroy(ST* pst);
// void STPush(ST* pst, STDataType x);
// void STPop(ST* pst);
// STDataType STTop(ST* pst);
// bool STEmpty(ST* pst);
// int STSize(ST* pst);