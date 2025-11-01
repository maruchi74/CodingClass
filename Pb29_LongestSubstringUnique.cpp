// -- Longest Palindrome --
// -- https://www.geeksforgeeks.org/dsa/length-of-the-longest-substring-without-repeating-characters/
// Naive - substring staring from evey index : O(N^2), O(1)
// using sliding window : O(N), O(1)
// using last index of each character : O(N), O(1)

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::string;
using std::vector;
using std::max;

// brute-force
int longestUniqueSubstr(string& s)
{
    int n = s.size();
    int res = 0;

    for (int i = 0; i < n; i++)
    {
        vector<bool> vis(26, false);

        for (int j = i; j < n; j++)
        {
            if (vis[s[j] - 'a'] == true) 
                break;
            else
            {
                res = max(res, j - i + 1);
                vis[s[j] - 'a'] = true;
            }
        }
    }
    return res;
}

// using sliding window : O(N) / O(1)
int longestUniqueSubstr2(string& s)
{
    if (s.length() == 0 || s.length() == 1) 
        return s.length();
    
    int res = 0;
    vector<bool> vis(128, false);

    int left = 0;

    for (int right = 0; right < s.length(); right++)
    {
        while (vis[s[right]] == true)
        {
            vis[s[left]] = false;
            left++;
        }

        vis[s[right]] = true;
        res = max(res, right - left + 1);
    }

    return res;
}

// optimized sliding window : O(n) / O(1)
int longestUniqueSubstr3(string& s)
{
    int n = s.size();
    int res = 0;

    vector<int> lastIndex(26, -1);

    int start = 0;

    for (int end = 0; end < n; end++)
    {
        start = max(start, lastIndex[s[end] - 'a'] + 1);
        res = max(res, end - start + 1);
        lastIndex[s[end] - 'a'] = end;
    }

    return res;
}



int main()
{
    string s = "geeksforgeeks";

    cout << longestUniqueSubstr(s) << endl;
    cout << longestUniqueSubstr2(s) << endl;
    cout << longestUniqueSubstr3(s) << endl;

    return 0;
}