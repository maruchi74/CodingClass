// == Longest Palindromic Substring ==
// ??? Using Dynamic Programming - O(n^2) time and O(n^2) space
// Using Expansion from center - O(n^2) time and O(1) space
// ??? Using Manacher’s Algorithm - O(n) time and O(n) space


#include <iostream>
#include <vector>
#include <string>

using std::cout;
using std::endl;
using std::vector;
using std::string;


// using Expansion from center : O(n^2) and O(1)
string getLongestPal1(string& s)
{
    int n = s.length();
    int start = 0, maxLen = 1;

    if (n < 2) return s;

    for (int i = 0; i < n; i++) {
        // j = 0 means odd and j = 1 means even length
        for (int j = 0; j <= 1; j++) {
            int low = i;
            int high = i + j;

            while (low >= 0 && high < n && s[low] == s[high])
            {
                int currLen = high - low + 1;
                if (currLen > maxLen)
                {
                    start = low;
                    maxLen = currLen;
                }
                low--;
                high++;
            }
        }
    }
    return s.substr(start, maxLen);
}

// using Expansion from center 2 : O(n^2) and O(1)
string expandFromCenter(const string& s, int left, int right)
{
    while (left >= 0 && right < s.size() && s[left] == s[right]) {
        left--;
        right++;
    }
    return s.substr(left+1, right-left-1);
}
string getLongestPal2(string& s)
{
    if (s.size() < 2) return s;

    string longest = "";
    for (int i = 0; i < s.size(); i++) {
        string odd = expandFromCenter(s, i, i);
        string even = expandFromCenter(s, i, i+1);

        if (odd.size() > longest.size()) longest = odd;
        if (even.size() > longest.size()) longest = even;
    }
    return longest;
}

// // Using Manacher’s Algorithm - O(n) time and O(n) space
// string getLongestPal3(string& s)
// {
// }

int main() 
{
    string s = "forgeeksskeegfor";
    cout << getLongestPal1(s) << endl;
    cout << getLongestPal2(s) << endl;
    return 0;
}