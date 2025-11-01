// -- Reverse Polish Notation --

#include <iostream>
#include <string>
#include <vector>
#include <stack>

using std::endl;
using std::cout;
using std::string;
using std::vector;
using std::stack;
using std::stoi;

int eval(vector<string>& A)
{
    stack<int> st;
    for (int i = 0; i < A.size(); i++)
    {
        if (A[i] != "+" && A[i] != "-" && A[i] != "/" && A[i] != "*")
        {
            st.push(stoi(A[i]));
            // continue;
        }
        else
        {
            int b = st.top();
            st.pop();
            int a = st.top();
            st.pop();

            if (A[i] == "+") st.push(a + b);
            else if (A[i] == "-") st.push(a - b);
            else if (A[i] == "*") st.push(a * b);
            else st.push(a / b);
        }
    }
    return st.top();
}

// --- //
int main()
{
    // vector<string> A = 
    //                   { "10", "6", "9",  "3", "+", "-11", "*",
    //                      "/",  "*", "17", "+", "5", "+" };

    vector<string> A = { "2", "1", "+", "3", "*" }; // expect 9


    cout << eval(A) << endl;

    return 0;
}
