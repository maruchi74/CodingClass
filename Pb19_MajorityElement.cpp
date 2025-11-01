// Majority element by Boyer-Moore Majority Voting Algorithm
// O(N) time complexity and O(1) space complecity

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;

int majorityElement(vector<int>& nums)
{
    int count = 0;
    int candidate = 0;

    for (int num : nums) {
        if (count == 0) 
            candidate = num;

        // count += (num == candidate) ? 1: -1;
        if (candidate == num)
            count++;
        else
            count--;
    }

    return candidate;
}

int main()
{
    vector<int> nums = {1,2,3,4,5,2,3,2};
    // vector<int> nums = {1,2,3,4,5,2,3,2, 0, 0, 0, 0};

    int res = majorityElement(nums);

    cout << res << endl;

}
