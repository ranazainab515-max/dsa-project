#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include "../Parcel.h"
using namespace std;
using namespace chrono;

struct Node
{
    Parcel data;
    Node* next;
};

Node* head = NULL;
Node* tail = NULL;
int listCount = 0;

void listLoadData()
{
    Node* temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        delete temp;
    }

    tail = NULL;
    listCount = 0;

    ifstream file("Dataset/parcels.csv");

    if (!file)
    {
        cout << "File not found!";
        return;
    }

    string heading;
    getline(file, heading);

    Parcel p;

    while (listCount < 50000 && file >> p.id)
    {
        file.ignore(1000, ',');
        getline(file, p.sender, ',');
        getline(file, p.receiver, ',');
        getline(file, p.destination, ',');

        file >> p.weight;
        file.ignore(1000, ',');
        getline(file, p.status);

        Node* newNode = new Node;
        newNode->data = p;
        newNode->next = NULL;

        if (head == NULL)
            head = newNode;
        else
            tail->next = newNode;

        tail = newNode;
        listCount++;
    }

    file.close();
    cout << "\nData Loaded: " << listCount;
}

void listInsertParcel()
{
    Parcel p;

    cout << "\nEnter Parcel ID: ";
    cin >> p.id;

    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->data.id == p.id)
        {
            cout << "\nID Already Exists!";
            return;
        }
        temp = temp->next;
    }

    cout << "Sender: ";
    cin >> p.sender;
    cout << "Receiver: ";
    cin >> p.receiver;
    cout << "Destination: ";
    cin >> p.destination;
    cout << "Weight: ";
    cin >> p.weight;
    cout << "Status: ";
    cin >> p.status;

    Node* newNode = new Node;
    newNode->data = p;
    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else
        tail->next = newNode;

    tail = newNode;
    listCount++;

    cout << "\nParcel Added!";
}

void listSearchParcel()
{
    int id;
    cout << "\nEnter Parcel ID: ";
    cin >> id;

    auto start = high_resolution_clock::now();

    Node* temp = head;
    bool found = false;

    while (temp != NULL)
    {
        if (temp->data.id == id)
        {
            found = true;
            break;
        }
        temp = temp->next;
    }

    auto end = high_resolution_clock::now();

    long long timeTaken =
        duration_cast<microseconds>(end - start).count();

    if (found)
        cout << "\nParcel Found!";
    else
        cout << "\nParcel Not Found!";

    cout << "\nExecution Time: " << timeTaken << " microseconds";
    cout << "\nSearch Time Complexity: O(n)";
}

void listDisplayParcel()
{
    Node* temp = head;

    if (temp == NULL)
    {
        cout << "\nList is Empty!";
        return;
    }

    while (temp != NULL)
    {
        cout << "\nID: " << temp->data.id;
        cout << " | Destination: " << temp->data.destination;
        cout << " | Status: " << temp->data.status;

        temp = temp->next;
    }

    cout << "\nTraversal Time Complexity: O(n)";
}

void listMemory()
{
    cout << "\nTotal Records: " << listCount;
    cout << "\nEstimated Node Memory: "
         << listCount * sizeof(Node) << " bytes";

    cout << "\n\nTime Complexities:";
    cout << "\nInsertion: O(n)";
    cout << "\nSearch: O(n)";
    cout << "\nTraversal: O(n)";
    cout << "\nSpace Complexity: O(n)";
}

void benchmarkLinkedList(ofstream& file)
{
    int sizes[3] = {10000, 25000, 50000};

    for (int k = 0; k < 3; k++)
    {
        listLoadData();

        int n = sizes[k];

        if (listCount < n)
            return;

        Node* temp = head;

        for (int i = 1; i < n; i++)
            temp = temp->next;

        Node* extra = temp->next;
        temp->next = NULL;
        tail = temp;
        listCount = n;

        while (extra != NULL)
        {
            temp = extra;
            extra = extra->next;
            delete temp;
        }

        auto start = high_resolution_clock::now();

        // 3000 Insertions
        for (int i = 0; i < 3000; i++)
        {
            Node* newNode = new Node;

            newNode->data.id = 900000 + i;
            newNode->data.sender = "Test";
            newNode->data.receiver = "Test";
            newNode->data.destination = "Test";
            newNode->data.weight = 1;
            newNode->data.status = "Pending";
            newNode->next = NULL;

            tail->next = newNode;
            tail = newNode;
            listCount++;
        }

        // 4000 Searches
        for (int i = 0; i < 4000; i++)
        {
            int id = i + 1;
            Node* current = head;

            while (current != NULL)
            {
                if (current->data.id == id)
                    break;

                current = current->next;
            }
        }

        // 3000 Traversals
        for (int i = 0; i < 3000; i++)
        {
            Node* current = head;

            while (current != NULL)
                current = current->next;
        }

        auto end = high_resolution_clock::now();

        long long timeTaken =
            duration_cast<microseconds>(end - start).count();

        file << "Linked List," << n << ",10000,"
             << timeTaken << ","
             << listCount * sizeof(Node) << "\n";
    }
}

void linkedListMenu()
{
    listLoadData();

    int choice;

    do
    {
        cout << "\n\n===== LINKED LIST =====";
        cout << "\n1. Insert Parcel";
        cout << "\n2. Search Parcel";
        cout << "\n3. Display Parcels";
        cout << "\n4. Memory and Complexity";
        cout << "\n5. Back";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1)
            listInsertParcel();
        else if (choice == 2)
            listSearchParcel();
        else if (choice == 3)
            listDisplayParcel();
        else if (choice == 4)
            listMemory();

    } while (choice != 5);
}