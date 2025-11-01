// == Valid Anagram == 
// using sort, 
// using hash map, 
// using frequent array

#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using std::cout;
using std::endl;
using std::string;
using std::unordered_map;
using std::vector;

//
bool areAnagrams_1(string& s1, string& s2)
{
    if (s1.length() != s2.length()) return false;

    sort(s1.begin(), s1.end());
    sort(s2.begin(), s2.end());

    return s1 == s2;
}

//
bool areAnagrams_2(string& s1, string& s2)
{
    if (s1.length() != s2.length()) return false;

    unordered_map<char, int> charCount;

    for (char ch : s1) charCount[ch] += 1;
    for (char ch : s2) charCount[ch] -= 1;

    for (auto& pair : charCount) {
        if (pair.second != 0) return false;
    }
    
    return true;
}

// 
bool areAnagrams_3(string& s1, string& s2)
{
    if (s1.length() != s2.length()) return false;

    vector<int> freq(26, 0);

    for (char ch : s1) freq[ch - 'a']++;
    for (char ch : s2) freq[ch - 'a']--;

    for (int count : freq) {
        if (count != 0) return false;
    }

    return true;
}


int main()
{
    string s1 = "geeks";
    string s2 = "kseeg";

    // bool result = areAnagrams_1(s1, s2);
    // bool result = areAnagrams_2(s1, s2);
    bool result = areAnagrams_3(s1, s2);

    if (result) cout << "true" << endl;
    else cout << "false" << endl;

    return 0;
}