#include <iostream>
using namespace std;

int stackArray[100], topIndex = -1;

void push(int value) {
    if (topIndex == 99)
        cout << "Stack Overflow\n";
    else
        stackArray[++topIndex] = value;
}

void pop() {
    if (topIndex == -1)
        cout << "Stack Underflow\n";
    else
        cout << "Popped: " << stackArray[topIndex--] << '\n';
}

void display() {
    if (topIndex == -1)
        cout << "Stack is empty\n";
    else
        for (int i = topIndex; i >= 0; i--)
            cout << stackArray[i] << '\n';
}

int main() {
    int choice, value;
    do {
        cout << "\n1.Push 2.Pop 3.Display 0.Exit\n";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter value: ";
            cin >> value;
            push(value);
        } else if (choice == 2) pop();
        else if (choice == 3) display();
    } while (choice != 0);
}
