#include <vector>
#include <iostream>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 5};
    int* dynamicArray = new int[10];
    
    for (int i = 0; i < 10; ++i) {
        dynamicArray[i] = i * 10;
    }
    
    // 设置断点在这里
    std::cout << "Debug point" << std::endl;
    
    delete[] dynamicArray;
    return 0;
}