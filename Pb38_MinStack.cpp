// == Min Stack ==
// using an Auxiliary Stack : O(1), O(N)
// using a Pair in Stack : O(1), O(N)
// without Extra Space : O(1), O(1)

#include <iostream>
#include <stack>
#include <algorithm>

using std::cout;
using std::endl;
using std::stack;
using std::pair;
using std::min;

// using an Auxiliary Stack : O(1), O(N)
class SpecialStack
{
    stack<int> s;
    stack<int> minStack;

public:
    void push(int x)
    {
        s.push(x);
        if (minStack.empty() || x <= minStack.top())
            minStack.push(x);
        else 
            minStack.push(minStack.top());
    }

    int pop()
    {
        if (s.empty()) return -1;

        int poppedElement = s.top();
        s.pop();
        minStack.pop();
        return poppedElement;
    }

    int peek()
    {
        if (s.empty()) return -1;

        return s.top();
    }

    bool isEmpty()
    {
        return s.empty();
    }

    int getMin()
    {
        // if (minStack.empty()) return -1;
        // return minStack.top();

        return minStack.empty() ? -1 : minStack.top();
    }
};

// using a Pair in Stack : O(1), O(N)
class SpecialStack2
{
    stack<pair<int, int>> s;

public:
    SpecialStack2() {}

    void push(int x)
    {
        int newMin = s.empty() ? x : min(x, s.top().second);
        s.push({x, newMin});
    }

    void pop()
    {
        if (!s.empty()) s.pop();
    }

    int peek()
    {
        if (s.empty()) return -1;

        int top = s.top().first;
        return top;
    }

    int getMin()
    {
        if (s.empty()) return -1;

        int mn = s.top().second;
        return mn;
    }
};

// without Extra Space : O(1), O(1)
class SpecialStack3
{
    stack<int> s;
    int minEle;

public:
    SpecialStack3() { minEle = -1; }

    void push(int x)
    {
        if (s.empty())
        {
            minEle = x;
            s.push(x);
        }
        else if (x < minEle)
        {
            s.push(2 * x - minEle);
            minEle = x;
        }
        else 
            s.push(x);
    }

    void pop()
    {
        if (s.empty()) return;

        int top = s.top();
        s.pop();

        if (top < minEle) minEle = 2 * minEle - top;
    }

    int peek()
    {
        if (s.empty()) return -1;

        int top = s.top();
        return (minEle > top) ? minEle : top;
    }

    int getMin()
    {
        if (s.empty()) return -1;

        return minEle;
    }
};

int main()
{
    SpecialStack stk;
    stk.push(18);
    stk.push(19);
    stk.push(29);
    stk.push(15);
    stk.push(16);

    cout << stk.getMin() << endl;

    SpecialStack2 stk2;
    stk2.push(18);
    stk2.push(19);
    stk2.push(29);
    stk2.push(15);
    stk2.push(16);

    cout << stk2.getMin() << endl;

    SpecialStack3 stk3;
    stk3.push(18);
    stk3.push(19);
    stk3.push(29);
    stk3.push(15);
    stk3.push(16);

    cout << stk3.getMin() << endl;

    return 0;
}