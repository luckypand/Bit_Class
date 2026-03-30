#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <string>
#include <vector>
#include <stack>
using namespace std;

class Solution {
public:
    vector<int> productExceptSelf(vector<int>& nums) {
        int n = nums.size();
        vector<int> L(n,1);
        vector<int> R(n,1);
        vector<int> ans;

        for(int i = 1;i < n;i++)
        {
            L[i] = L[i - 1] * nums[i - 1];
        }
        for(int j = n - 2;j >= 0;j--)
        {
            R[j] = R[j + 1] * nums[j + 1];
        }
        for(int k = 0;k < n;k++)
        {
            ans.push_back(R[k] * L[k]);
        }
        return ans;
    }
};

int main()
{
    Solution s;
    vector<int> nums = {1,2,3,4};
    vector<int> ans = s.productExceptSelf(nums);
    for(int i = 0;(size_t)i < ans.size();i++)
    {
        cout << ans[i] << " ";
    }

    cin.get();
}

