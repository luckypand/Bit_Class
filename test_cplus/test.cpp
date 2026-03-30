#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    vector<int> plusOne(vector<int>& digits) {
        int n = digits.size();

        for(int i = n - 1;i >= 0;i--)  //从末向前
        {
            if(9 != digits[i]) //非全9 和 不带9共享一个逻辑
            {
                digits[i]++;
                return digits;
            }
            else  
            {
                digits[i] = 0;
            }
        }

        digits.reserve(n + 1);
        digits[0] = 1;

        return digits;
    }
};

int main() {

    cin.get();
}