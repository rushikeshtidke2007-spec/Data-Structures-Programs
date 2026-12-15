#include <iostream>
using namespace std;

struct Student {
    int rollNo;
    int marks;
};

int main() {
    Student s[5];

    for (int i = 0; i < 5; i++) {
        cout << "Roll number and marks: ";
        cin >> s[i].rollNo >> s[i].marks;
    }

    int maxIndex = 0;
    cout << "\nRoll Number\tMarks\n";
    for (int i = 0; i < 5; i++) {
        cout << s[i].rollNo << "\t\t" << s[i].marks << '\n';
        if (s[i].marks > s[maxIndex].marks) maxIndex = i;
    }

    cout << "\nHighest: Roll " << s[maxIndex].rollNo
         << ", Marks " << s[maxIndex].marks << '\n';
}
