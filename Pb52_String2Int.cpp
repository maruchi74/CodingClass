// -- String to Integer --

#include <iostream>
#include <string>
#include <climits>

using std::cout;
using std::endl;
using std::string;

int myAtoi(string s)
{
    int i = 0, n = s.size();
    long long result = 0;
    int sign = 1;

    // 1. ignore empty space
    while (i < n && s[i] == ' ') i++;

    // 2. check sign
    if (i < n && (s[i] == '+' || s[i] == '-'))
    {
        if (s[i] == '-') sign = -1;
        i++;
    }

    // 3. numeric conversion
    while (i < n && s[i] >= '0' && s[i] <= '9')
    {
        int digit = s[i] - '0';

        // 4. check overflow [-2^31, 2^31-1]
        if ( result > (INT_MAX - digit)/10 )
            return (sign == 1) ? INT_MAX : INT_MIN;

        result = result*10 + digit;
        i++;
    }

    return (int)(sign * result);
}


int main() 
{
    cout << myAtoi("42135") << endl;          // 42135
    cout << myAtoi("   -042") << endl;     // -42
    cout << myAtoi("1337c0d3") << endl;    // 1337
    cout << myAtoi("0-1") << endl;         // 0
    cout << myAtoi("words and 987") << endl; // 0
    cout << myAtoi("91283472332") << endl; // INT_MAX (2147483647)
    return 0;
}