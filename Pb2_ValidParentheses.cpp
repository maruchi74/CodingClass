// == Valid Parentheses ==
// [Approach 1] Using Stack - O(n) Time and O(n) Space
// [Approach 2] Without using Stack - O(n) Time and O(1) Space
// [Approach 3] Without using Stack - O(n) Time and O(1) Space : for in loop

#include <iostream>
#include <stack>
#include <vector>
#include <string>

using namespace std;

// using stack - O(n), O(n)
bool isValidParentheses1(string& s)
{
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '{' || c == '[')
            st.push(c);

        else if (c == ')' || c == '}' || c == ']') {
            if (st.empty()) return false;

            char top = st.top();

            if ( ( c == ')' && top != '(' ) ||
                 ( c == '}' && top != '{' ) ||
                 ( c == ']' && top != '[' ) )
                return false;

            st.pop();
        }
    }

    return st.empty();
}

// - change the original
// inplace, without using stack - O(n), O(1) 
bool isValidParentheses2(string& s)
{
    int top = -1;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] == '(' || s[i] == '{' || s[i] == '[')
            s[++top] = s[i];
        else if (s[i] == ')' || s[i] == '}' || s[i] == ']') {
            if (top == -1) 
                return false;
            if ( ( s[i] == ')' && s[top] != '(' ) ||
                 ( s[i] == '}' && s[top] != '{' ) ||
                 ( s[i] == ']' && s[top] != '[' ) )
                return false;
            top--;
        }
    }
    return top == -1;
}

// using for in loop
bool isValidParentheses3(string& s)
{
    int top = -1;

    for (char& c : s) {
        if (c == '(' || c == '{' || c == '[')
            s[++top] = c;
        else if (c == ')' || c == '}' || c == ']') {
            if (top == -1) 
                return false;
            if ( ( c == ')' && s[top] != '(' ) ||
                 ( c == '}' && s[top] != '{' ) ||
                 ( c == ']' && s[top] != '[' ) )
                return false;
            top--;
        }
    }
    return top == -1;
}

// ---- //
int main() 
{
    string s="[()()]{}";
    // cout<<(isValidParentheses1(s) ? "true" : "false") << endl;
    // cout<<(isValidParentheses2(s) ? "true" : "false") << endl;
    cout<<(isValidParentheses3(s) ? "true" : "false") << endl;


    return 0;
}