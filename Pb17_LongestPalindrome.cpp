// == Longest Palindrome == Greedy ?? 
// --- including small and/or big letter
// using hash map
// using vector 

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using std::string;
using std::vector;
using std::unordered_map;
using std::cout;
using std::endl;

// using unordered_map
int longestPalindrome(const string& s)
{
    unordered_map<char, int> char_counts;
    for (char c : s) {
        char_counts[c]++;
    }

    int total_length = 0;
    bool has_odd_count = false;

    for (auto const& pair : char_counts) 
    {
        int count = pair.second;
        total_length += (count / 2) * 2;

        if (count % 2 == 1) has_odd_count = true;
    }

    if (has_odd_count) total_length += 1;

    return total_length;
}

// using vector
int longestPalindrome2(const string& s)
{
    vector<int> count(128, 0);
    for (char c : s) 
        count[c]++;

    int length = 0;
    bool hasOdd = false;

    for (int c : count) {
        length += (c / 2) * 2;
        if (c % 2 == 1) hasOdd = true;
    }

    return hasOdd ? length+1 : length;
}

// === //
int main()
{
    string s1 = "abcccdd";
    cout << longestPalindrome(s1) << endl;
    cout << longestPalindrome2(s1) << endl;

    return 0;
}