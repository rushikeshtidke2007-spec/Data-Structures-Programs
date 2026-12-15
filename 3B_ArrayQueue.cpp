#include <iostream>
using namespace std;

int queueArray[100], frontIndex = -1, rearIndex = -1;

void insertQueue(int value) {
    if (rearIndex == 99)
        cout << "Queue is full\n";
    else {
        if (frontIndex == -1) frontIndex = 0;
        queueArray[++rearIndex] = value;
    }
}

void deleteQueue() {
    if (frontIndex == -1 || frontIndex > rearIndex)
        cout << "Queue is empty\n";
    else
        cout << "Deleted: " << queueArray[frontIndex++] << '\n';
}

void displayQueue() {
    if (frontIndex == -1 || frontIndex > rearIndex)
        cout << "Queue is empty\n";
    else
        for (int i = frontIndex; i <= rearIndex; i++)
            cout << queueArray[i] << ' ';
    cout << '\n';
}

int main() {
    int choice, value;
    do {
        cout << "\n1.Insert 2.Delete 3.Display 0.Exit\n";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter value: ";
            cin >> value;
            insertQueue(value);
        } else if (choice == 2) deleteQueue();
        else if (choice == 3) displayQueue();
    } while (choice != 0);
}
