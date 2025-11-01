// == Valid Palindrome : ==
// naive approach
// two pointer tech. --

#include <iostream>
#include <string>
#include <algorithm>

using std::cout;
using std::endl;
using std::string;
using std::isalnum;
using std::tolower;
using std::reverse;

// O(n) / O(n)
bool isPalindrome_1(const string& s)
{
    string s1 = "";
    for (char ch : s)
    {
        if (isalnum(ch)) s1.push_back(tolower(ch));
    }
    string rev = s1;
    reverse(rev.begin(), rev.end());

    return s1 == rev;
}

// O(n) / O(1)
bool isPalindrome_2(const string& s)
{
    int i = 0;
    int j = s.length() - 1;

    while (i < j)
    {
        if (!isalnum(s[i])) 
            i++;
        else if (!isalnum(s[j])) 
            j--;
        else if (tolower(s[i]) == tolower(s[j]))
            i++, j--;
        else 
            return false;
    }

    return true;
}

int main()
{
    // string s = "Too hot to hoot.";
    string s = "A man, a plan, a canal: Panama";

    // bool result = isPalindrome_1(s);
    bool result = isPalindrome_2(s);

    cout << (result ? "true" : "false") << endl;

    return 0;
}