// == Basic Calculator 
// using stack

#include <iostream>
#include <string>
#include <stack>
#include <cctype>

using namespace std;

int calculate(string& s) {
    stack<int> st;
    int result = 0;
    int sign = 1;

    st.push(sign);

    for (int i = 0; i < s.length(); i++) {
        char ch = s[i];

        if (isdigit(ch)) {
            long long num = 0;
            while (i < s.length() && isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            result += sign * num;
            i--;
        } 
        else if (ch == '+') {
            sign = st.top();
        } 
        else if (ch == '-') {
            sign = -st.top();
        } 
        else if (ch == '(') {
            st.push(sign);
        } 
        else if (ch == ')') {
            st.pop();
        } 
    }
    
    return result;
}

// ---- //
int main() 
{
    std::string s1 = "1 + 1";
    std::string s2 = " 2-1 + 2 ";
    std::string s3 = "(1+(4+5+2)-3)+(6+8)";
    std::string s4 = "- (3 + (4 + 5))";

    std::cout << "\"" << s1 << "\" = " << calculate(s1) << std::endl; // Output: 2
    std::cout << "\"" << s2 << "\" = " << calculate(s2) << std::endl; // Output: 3
    std::cout << "\"" << s3 << "\" = " << calculate(s3) << std::endl; // Output: 23
    std::cout << "\"" << s4 << "\" = " << calculate(s4) << std::endl; // Output: -12

    return 0;
}