
#include <iostream>
using namespace std;

void arrayMenu();
void linkedListMenu();
void avlMenu();
void runBenchmark();

int main()
{
    int choice;

    do
    {
        cout << "\n========================";
        cout << "\n       WAYPOINT 5";
        cout << "\n========================";

        cout << "\n1. Array";
        cout << "\n2. Linked List";
        cout << "\n3. AVL Tree";
        cout << "\n4. Benchmark";
        cout << "\n5. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1)
            arrayMenu();
        else if (choice == 2)
            linkedListMenu();
        else if (choice == 3)
            avlMenu();
        else if (choice == 4)
            runBenchmark();
        else if (choice == 5)
            cout << "\nProgram Closed!";
        else
            cout << "\nInvalid Choice!";

    } while (choice != 5);

    return 0;
}