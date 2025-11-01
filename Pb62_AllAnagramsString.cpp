// == Find all anagrams in a string ==
// Naive Solution - O((m log m) + (n-m+1)(m log m) ) Time & O(m) Space
// Hashing and Window Sliding - O(26 * (n - m) + m) Time & O(m + 26) Space
// Optimized version - O(N)

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::string;
using std::sort;

// using sliding : O((m log m) + (n-m+1)(m log m) ) Time & O(m) Space
// based on sort
vector<int> search(string& pat, string& txt)
{
    int n = txt.length(), m = pat.length();

    string sortedpat = pat;
    sort(sortedpat.begin(), sortedpat.end());

    vector<int> res;
    for (int i = 0; i <= n-m; i++) {
        string curr = "";
        for (int k = i; k < m+i; k++)
            curr.push_back(txt[k]);
        sort(curr.begin(), curr.end());

        if (sortedpat == curr)
            res.push_back(i);
    }

    return res;
}

// Hashing and Sliding window : O(26 * (n - m) + m) Time & O(m + 26) Space
vector<int> search2(string& pat, string& txt)
{
    int n = txt.length(), m = pat.length();

    vector<int> res;

    vector<int> countP(26, 0), countTW(26, 0);

    for (int i = 0; i < m; i++) {
        countP[pat[i] - 'a']++;
        countTW[txt[i] - 'a']++;
    }

    for (int i = m; i < n; i++) {
        if (countP == countTW)
            res.push_back(i-m);
        
        countTW[txt[i] - 'a']++;
        countTW[txt[i-m] - 'a']--;
    }

    if (countP == countTW)
        res.push_back(n-m);

    return res;
}

// Optimized - Hashing and Sliding window : O(n) Time & O(m + 26) Space
vector<int> search3(string& pat, string& txt)
{
    int n = txt.length(), m = pat.length();
    if (m > n) return {};

    vector<int> indices;
    vector<int> countP(26, 0), countTW(26, 0);

    for (char c : pat) countP[c - 'a']++;
    for (int i = 0; i < m; i++) countTW[txt[i] - 'a']++;

    if (countP == countTW) indices.push_back(0);

    for (int i = m; i < n; i++) {
        countTW[txt[i] - 'a']++;
        countTW[txt[i-m] - 'a']--;

        if (countP == countTW)
            indices.push_back(i - m + 1);
    }

    return indices;
}



int main() 
{
    string txt = "bacdgabcda";
    string pat = "abcd";
    // vector<int> result = search(pat, txt);
    vector<int> result = search2(pat, txt);
    // vector<int> result = search3(pat, txt);
  
    for (int idx : result)
        cout << idx << " ";
    cout << endl;

    return 0;
}
