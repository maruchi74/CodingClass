// -- First Bad Version : binary search --
// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

#include <iostream>
using std::cout;
using std::endl;

bool isBadVersion(int version);

class Solution
{
public:
    int firstBadVersion(int n)
    {
        int left = 1;
        int right = n;
        int firstBad = n;

        while (left <= right)
        {
            int mid = left + (right - left) / 2;

            if (isBadVersion(mid))
            {
                firstBad = mid;
                right = mid - 1;
            }
            else 
                left = mid + 1;
        }

        return firstBad;
    }

};

//API
bool isBadVersion(int version) {
    // Example: bad version is 4
    int BAD_VERSION = 4; // This would be the 'bad' parameter in the problem
    return version >= BAD_VERSION;
}

int main() {
    Solution sol;
    int n1 = 5;
    int bad1 = 4; // For testing
    // You'd need to mock isBadVersion to return true for >=bad1
    cout << "First bad version for n=" << n1 << ", bad=" << bad1 << " is: " 
         << sol.firstBadVersion(n1) << endl; // Expected: 4

    int n2 = 1;
    int bad2 = 1; // For testing
    // You'd need to mock isBadVersion to return true for >=bad2
    cout << "First bad version for n=" << n2 << ", bad=" << bad2 << " is: " 
         << sol.firstBadVersion(n2) << endl; // Expected: 1

    return 0;
}