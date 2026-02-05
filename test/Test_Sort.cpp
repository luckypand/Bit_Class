#include "_Sort.h"

void Test()
{
    int a[] = {3,1,4,2,7,9,11,6,789,13};
    // int a[] = {3,1,4};
    // int a[] = {1,2,3,4,5,6,7,8,9,10};
    // int a[] = {3, 3, 1, 2,2,2,2,2,2,3};
    int n = sizeof a / sizeof(int); 

    bucket_sort(a,n,10);
    PrintArray(a,n);    
}

void Test_1()
{
    srand(0);
    int n = 10000;
    int* b = (int* )malloc(sizeof(int) * n);

    for(int i = 0;i < n;i++)
    {
        *(b+i) = rand() % 10000;
    }

    auto start = std::chrono::high_resolution_clock::now();
    bucket_sort(b,n,10);
    auto end = std::chrono::high_resolution_clock::now();
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    cout << us.count() << ":time use" << endl;

    PrintArray(b,n);   
}

int main()
{
    Test_1();

    cin.get();
}