#include <iostream>
using namespace std;

const int SIZE = 5;
int queueArray[SIZE], frontIndex = -1, rearIndex = -1;

bool isFull() {
    return (rearIndex + 1) % SIZE == frontIndex;
}

bool isEmpty() {
    return frontIndex == -1;
}

void placeOrder(int order) {
    if (isFull()) {
        cout << "Maximum orders reached\n";
        return;
    }

    if (isEmpty()) frontIndex = 0;
    rearIndex = (rearIndex + 1) % SIZE;
    queueArray[rearIndex] = order;
}

void serveOrder() {
    if (isEmpty()) {
        cout << "No pending orders\n";
        return;
    }

    cout << "Served order: " << queueArray[frontIndex] << '\n';
    if (frontIndex == rearIndex)
        frontIndex = rearIndex = -1;
    else
        frontIndex = (frontIndex + 1) % SIZE;
}

void display() {
    if (isEmpty()) {
        cout << "No pending orders\n";
        return;
    }

    int i = frontIndex;
    while (true) {
        cout << queueArray[i] << ' ';
        if (i == rearIndex) break;
        i = (i + 1) % SIZE;
    }
    cout << '\n';
}

int main() {
    int choice, order;
    do {
        cout << "\n1.Place Order 2.Serve Order 3.Display 0.Exit\n";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter order number: ";
            cin >> order;
            placeOrder(order);
        } else if (choice == 2) serveOrder();
        else if (choice == 3) display();
    } while (choice != 0);
}
