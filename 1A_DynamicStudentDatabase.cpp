#include <iostream>
#include <cstring>
#include <iomanip>
#include <chrono>
using namespace std;
using namespace chrono;

struct Student {
    int id;
    char name[30];
    float cgpa;
};

Student* students = nullptr;
int count = 0, capacity = 2;

void expand() {
    capacity *= 2;
    students = (Student*)realloc(students, capacity * sizeof(Student));
}

void addStudent() {
    if (count == capacity) expand();
    cout << "ID Name CGPA: ";
    cin >> students[count].id >> students[count].name >> students[count].cgpa;
    count++;
}

void display() {
    cout << "\nID\tName\tCGPA\n";
    for (int i = 0; i < count; i++)
        cout << students[i].id << '\t' << students[i].name << '\t'
             << fixed << setprecision(2) << students[i].cgpa << '\n';
}

void sortByName() {
    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (strcmp(students[i].name, students[j].name) > 0)
                swap(students[i], students[j]);
}

void sortByCGPA(bool ascending) {
    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if ((ascending && students[i].cgpa > students[j].cgpa) ||
                (!ascending && students[i].cgpa < students[j].cgpa))
                swap(students[i], students[j]);
}

int linearSearch(int id) {
    for (int i = 0; i < count; i++)
        if (students[i].id == id) return i;
    return -1;
}

int binarySearchById(int id) {
    int low = 0, high = count - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (students[mid].id == id) return mid;
        if (students[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

int main() {
    students = (Student*)malloc(capacity * sizeof(Student));

    int choice;
    do {
        cout << "\n1.Add 2.Display 3.Sort Name 4.Sort CGPA Asc 5.Sort CGPA Desc "
                "6.Linear Search 7.Binary Search 0.Exit\n";
        cin >> choice;

        if (choice == 1) addStudent();
        else if (choice == 2) display();
        else if (choice == 3) sortByName();
        else if (choice == 4) sortByCGPA(true);
        else if (choice == 5) sortByCGPA(false);
        else if (choice == 6 || choice == 7) {
            int id;
            cout << "Enter ID: ";
            cin >> id;

            auto start = high_resolution_clock::now();
            int result = (choice == 6) ? linearSearch(id) : binarySearchById(id);
            auto end = high_resolution_clock::now();

            if (result == -1) cout << "Not found\n";
            else cout << "Found: " << students[result].name << '\n';

            cout << "Time: "
                 << duration_cast<nanoseconds>(end - start).count()
                 << " ns\n";
        }
    } while (choice != 0);

    free(students);
}
