#include <iostream>
#include <string>
#include <vector>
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

        digits.resize(n + 1);
        digits[0] = 1;
        digits[n] = 0;

        return digits;
    }
};

int main() {
    vector<int> digits = {9};
    Solution solution;
    vector<int> result = solution.plusOne(digits);

    cin.get();

    return 0;
}