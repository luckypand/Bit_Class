#pragma once
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctime>
#include <sys/timeb.h>
#include <chrono>
#include <algorithm>
#include "_Stack.h"

#define TIME_START auto start = std::chrono::high_resolution_clock::now();
#define TIME_END(msg) \
    auto end = std::chrono::high_resolution_clock::now(); \
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start); \
    std::cout << msg << ": " << duration.count() << " ?s" << std::endl;

using namespace std;

typedef int bucket_type;

typedef struct bucket
{
    bucket_type num;
    struct bucket* next;
}KeyNode;

void PrintArray(int* a, int n);
void BubbleSort(int* a,int n);
void BubbleSort_improve(int* a,int n);
void InsertSort(int* a, int n);
void InsertSort_improve(int* a, int n);
void SelectSort(int* a, int n);
void ShellSort(int* a, int n);
void HeapSort(int* a, int n);
void QuickSort_dig(int* a, int left, int right);
void QuickSort_LR(int* a, int left, int right);
void QuickSort_FB(int* a, int begin, int end);
void QuickSortNonR(int* a, int left, int right);     //¿ìÅÅ·ÇµÝ¹é°æ±¾
void MergeSortNonR(int* a, int left, int right, int* tmp);
void MergeSort(int* a, int n);
void bucket_sort(int* a,int n,int bucket_size);
void CountSort(int* a, int n);

// void InsertSort(int* a, int n);
// void ShellSort(int* a, int n);
// void BubbleSort(int* a, int n);
// void SelectSort(int* a, int n);
// void HeapSort(int* a, int n);
// void QuickSort(int* a, int begin, int end);
// void QuickSortNonR(int* a, int begin, int end);
// void MergeSort(int* a, int n);
// void MergeSortNonR(int* a, int n);
// void CountSort(int* a, int n);