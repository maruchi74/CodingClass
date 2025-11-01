// == Minimum Window Substring ==
// Using Binary Search on Answer - O(n*log(n)) Time and O(1) Space:
// Using Window Sliding (optimized) / Hash map - O(n) Time and O(1) Space:


#include <iostream>
#include <vector>
#include <string>
#include <climits>
#include <unordered_map>

using std::cout;
using std::endl;
using std::vector;
using std::string;
using std::unordered_map;


// Using Binary Search on Answer


// Using Window Sliding (optimized) 
// -- using unordered_map
string smallestWindow(string& s, string& p) {

    if (s.size() < p.size()) return "";

    unordered_map<char, int> need, window;
    for (char c : p) need[c]++;

    int have = 0, needCount = need.size();
    int start = 0, minLen = INT_MAX, minStart = 0;

    for (int end = 0; end < s.size(); end++) {
        char c = s[end];
        window[c]++;

        if (need.count(c) && window[c] == need[c])
            have++;

        while (have == needCount) {
            if (end - start + 1 < minLen) {
                minLen = end - start + 1;
                minStart = start;
            }

            // Shrink from left
            char leftChar = s[start];
            window[leftChar]--;
            if (need.count(leftChar) && window[leftChar] < need[leftChar])
                have--;

            start++;
        }
    }

    return (minLen == INT_MAX) ? "" : s.substr(minStart, minLen);
}

// using frequent array (~ para hash map)
string smallestWindow2(string& s, string& t) 
{
    int m = s.length();
    int n = t.length();

    if (n == 0 || m == 0 || n > m) return "";

    vector<int> mapT(256, 0);

    for (char c : t) mapT[c]++;

    int required = 0;
    for (int count : mapT) {
        if (count > 0) 
            required++;
    }

    int formed = 0;
    int left = 0;
    int minLength = INT_MAX;
    int minStart = 0;

    vector<int> mapWindow(256, 0);

    for (int right = 0; right < m; right++) {
        char charR = s[right];
        mapWindow[charR]++;

        if (mapT[charR] > 0 && mapWindow[charR] == mapT[charR])
            formed++;      

        while (left <= right && formed == required) {
            int curLength = right - left + 1;
            if (curLength < minLength) {
                minLength = curLength;
                minStart = left;
            }

            char charL = s[left];
            mapWindow[charL]--;

            if (mapT[charL] > 0 && mapWindow[charL] < mapT[charL])
                formed--;

            left++;
        }
    }

    return (minLength == INT_MAX ? "" : s.substr(minStart, minLength));
}

// using frequency array from geeks4geeks
// https://www.geeksforgeeks.org/dsa/find-the-smallest-window-in-a-string-containing-all-characters-of-another-string/
string smallestWindow3(string& s, string& p)
{
    int len1 = s.length();
    int len2 = p.length();

    if (len1 < len2) return "";

    vector<int> countP(256, 0);
    vector<int> countS(256, 0);

    for (int i = 0; i < len2; i++)
        countP[p[i]]++;

    int start = 0, start_idx = -1, min_len = INT_MAX;
    int count = 0;

    for (int j = 0; j < len1; j++) {
        countS[s[j]]++;

        if (countP[s[j]] != 0 && countS[s[j]] <= countP[s[j]])
            count++;

        if (count == len2) {
            while (countS[s[start]] > countP[s[start]] || countP[s[start]] == 0) 
            {
                if (countS[s[start]] > countP[s[start]]) 
                    countS[s[start]]--;
                start++;
            }

            int len = j - start + 1;
            if (min_len > len) {
                min_len = len;
                start_idx = start;
            }
        }
    }
    if (start_idx == -1) return "";

    return s.substr(start_idx, min_len);
} 

int main(){
    string s = "timetopractice";
    string p = "toc";

    cout << smallestWindow(s, p) << endl;
    cout << smallestWindow2(s, p) << endl;
    cout << smallestWindow3(s, p) << endl;

    return 0;
}