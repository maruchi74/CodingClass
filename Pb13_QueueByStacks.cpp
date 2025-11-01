// == Implement Queue using Stacks ==
// push, pop, peek, empty

#include <iostream>
#include <stack>

using std::cout;
using std::endl;
using std::stack;

// using std::queue;

using namespace std;

// 
class MyQueue 
{
private:
    stack<int> inputStack;
    stack<int> outputStack;

    void transferElements() {
        if (outputStack.empty()) { // to make FIFO
            while (!inputStack.empty()) {
                outputStack.push(inputStack.top());
                inputStack.pop();
            }
        }
    }

public:
    MyQueue() {}

    MyQueue(const MyQueue& other) 
    {
        inputStack = other.inputStack;
        outputStack = other.outputStack;
    } 

    // MyQueue(const MyQueue& other) : inputStack(other.inputStack), outputStack(other.outputStack) {}
    
    void push(int x) {
        inputStack.push(x);
    }
    
    int pop() {
        if (empty()) 
            throw runtime_error(" Queue is empty");
        transferElements();
        int frontElement = outputStack.top();
        outputStack.pop();
        return frontElement;
    }
    
    int peek() {
        transferElements();
        return outputStack.top();
    }
    
    bool empty() {
        return inputStack.empty() && outputStack.empty();
    }
};


void printQueue(const MyQueue& myque)
{
    MyQueue tempQ = myque;
    while (!tempQ.empty()) {
        cout << tempQ.pop() << ' ';
    }
    cout << endl;
}

int main()
{
    MyQueue myque;
    myque.push(1);
    myque.push(2);
    myque.push(3);
    myque.push(4);
    myque.push(5);
    printQueue(myque);

    myque.pop();
    printQueue(myque);

    myque.pop();
    printQueue(myque);

    cout << "Peeked element : " << myque.peek() << endl;
    printQueue(myque);

    cout << boolalpha;
    cout << "Empty? : " << myque.empty() << endl;


    
    return 0;
}
