// -- Letter Combinations of a Phone Number --
// using BFS

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <functional>

using std::cout;
using std::endl;
using std::vector;
using std::string;
using std::queue;
using std::function;

// using backTracking
vector<string> letterCombinations(string digits)
{
    if (digits.empty()) return {};
    
    vector<string> mapping = {
        "", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"
    };

    vector<string> result;
    string current;

    function<void(int)> backtrack = [&] (int index) 
    {
        if (index == digits.size()) {
            result.push_back(current);
            return;
        }

        string letters = mapping[digits[index] - '0'];
        for (char c : letters) {
            current.push_back(c);
            backtrack(index + 1);
            current.pop_back();
        }
    };

    backtrack(0);
    return result;
}

//
vector<string> possibleWords(vector<int>& arr)
{
    vector<string> mp = 
    {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

    vector<string> result;

    queue<string> q;
    q.push("");

    while (!q.empty())
    {
        string prefix = q.front();
        q.pop();

        if (prefix.length() == arr.size())
            result.push_back(prefix);
        else
        {
            int digit = arr[prefix.length()];
            if (digit < 2 || digit > 9)
                continue;
            
            for (char letter : mp[digit])
                q.push(prefix + letter);
        }
    }
    
    return result;
}

void printArr(vector<string>& words)
{
    for (string word : words)
        cout << word << " ";
    
    cout << endl;
}


int main() 
{
    string digits = "23";
    vector<string> output = letterCombinations(digits);

    cout << "Input: digits = \"" << digits << "\"" << endl;
    cout << "Output: [";
    for (int i = 0; i < output.size(); ++i) {
        cout << "\"" << output[i] << "\"";
        if (i < output.size() - 1) cout << ",";
    }
    cout << "]" << endl;

    // //
    // vector<int> arr = {2, 3};
    // vector<string> words = possibleWords(arr);
    // printArr(words);

    return 0;
}