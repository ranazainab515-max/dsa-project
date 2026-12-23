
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
    Node* left;
    Node* right;
    int height;
};

Node* root = NULL;
int avlCount = 0;

int height(Node* root)
{
    if (root == NULL) return 0;
    return root->height;
}

int bigger(int a, int b)
{
    if (a > b) return a;
    return b;
}

int balance(Node* root)
{
    if (root == NULL) return 0;
    return height(root->left) - height(root->right);
}

Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = bigger(height(y->left), height(y->right)) + 1;
    x->height = bigger(height(x->left), height(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = bigger(height(x->left), height(x->right)) + 1;
    y->height = bigger(height(y->left), height(y->right)) + 1;

    return y;
}

Node* avlInsert(Node* root, Parcel p)
{
    if (root == NULL)
    {
        Node* temp = new Node;
        temp->data = p;
        temp->left = NULL;
        temp->right = NULL;
        temp->height = 1;
        avlCount++;
        return temp;
    }

    if (p.id < root->data.id)
        root->left = avlInsert(root->left, p);
    else if (p.id > root->data.id)
        root->right = avlInsert(root->right, p);
    else
        return root;

    root->height = bigger(height(root->left), height(root->right)) + 1;

    int b = balance(root);

    if (b > 1 && p.id < root->left->data.id)
        return rightRotate(root);

    if (b < -1 && p.id > root->right->data.id)
        return leftRotate(root);

    if (b > 1 && p.id > root->left->data.id)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (b < -1 && p.id < root->right->data.id)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void avlClear(Node* current)
{
    if (current == NULL) return;

    avlClear(current->left);
    avlClear(current->right);
    delete current;
}

void avlLoadData()
{
    ifstream file("Dataset/parcels.csv");

    if (!file)
    {
        cout << "File not found!\n";
        return;
    }

    avlClear(root);
    root = NULL;
    avlCount = 0;

    string heading;
    getline(file, heading);

    while (avlCount < 50000)
    {
        Parcel p;

        if (!(file >> p.id)) break;

        file.ignore(1000, ',');
        getline(file, p.sender, ',');
        getline(file, p.receiver, ',');
        getline(file, p.destination, ',');
        file >> p.weight;
        file.ignore(1000, ',');
        getline(file, p.status);

        root = avlInsert(root, p);
    }

    file.close();
    cout << avlCount << " Parcels Loaded!\n";
}

void avlInsertParcel()
{
    if (avlCount >= 50000)
    {
        cout << "AVL Tree is full!\n";
        return;
    }

    Parcel p;

    cout << "Enter ID: ";
    cin >> p.id;
    cout << "Enter Sender: ";
    cin >> p.sender;
    cout << "Enter Receiver: ";
    cin >> p.receiver;
    cout << "Enter Destination: ";
    cin >> p.destination;
    cout << "Enter Weight: ";
    cin >> p.weight;
    cout << "Enter Status: ";
    cin >> p.status;

    int oldCount = avlCount;
    root = avlInsert(root, p);

    if (avlCount > oldCount)
        cout << "Parcel Added!\n";
    else
        cout << "Duplicate ID!\n";
}

void avlSearchParcel()
{
    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    auto start = high_resolution_clock::now();

    Node* current = root;

    while (current != NULL && current->data.id != id)
    {
        if (id < current->data.id)
            current = current->left;
        else
            current = current->right;
    }

    auto end = high_resolution_clock::now();

    long long timeTaken =
        duration_cast<microseconds>(end - start).count();

    if (current != NULL)
    {
        cout << "\nParcel Found!\n";
        cout << "Sender: " << current->data.sender << endl;
        cout << "Receiver: " << current->data.receiver << endl;
        cout << "Destination: " << current->data.destination << endl;
        cout << "Weight: " << current->data.weight << endl;
        cout << "Status: " << current->data.status << endl;
    }
    else
        cout << "Parcel Not Found!\n";

    cout << "Search Time: " << timeTaken << " microseconds\n";
}

void avlDisplayParcel(Node* current)
{
    if (current == NULL) return;

    avlDisplayParcel(current->left);

    cout << "\nID: " << current->data.id;
    cout << "\nSender: " << current->data.sender;
    cout << "\nReceiver: " << current->data.receiver;
    cout << "\nDestination: " << current->data.destination;
    cout << "\nWeight: " << current->data.weight;
    cout << "\nStatus: " << current->data.status << endl;

    avlDisplayParcel(current->right);
}

void avlMemory()
{
    cout << "\nMemory Usage: "
         << avlCount * sizeof(Node) << " bytes";
    cout << "\nSpace Complexity: O(n)";
    cout << "\nSearch Complexity: O(log n)";
    cout << "\nInsert Complexity: O(log n)\n";
}

void avlMenu()
{
    int choice;
    avlLoadData();

    do
    {
        cout << "\n1. Insert Parcel";
        cout << "\n2. Search Parcel";
        cout << "\n3. Display Parcels";
        cout << "\n4. Memory and Complexity";
        cout << "\n5. Back";
        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1) avlInsertParcel();
        else if (choice == 2) avlSearchParcel();
        else if (choice == 3) avlDisplayParcel(root);
        else if (choice == 4) avlMemory();

    } while (choice != 5);
}

// Benchmark
void avlBenchmarkTraversal(Node* current)
{
    if (current == NULL) return;

    avlBenchmarkTraversal(current->left);
    avlBenchmarkTraversal(current->right);
}

void benchmarkAVL(ofstream& output)
{
    int sizes[3] = {10000, 25000, 50000};

    for (int j = 0; j < 3; j++)
    {
        avlClear(root);
        root = NULL;
        avlCount = 0;

        ifstream file("Dataset/parcels.csv");
        if (!file) return;

        string heading;
        getline(file, heading);

        while (avlCount < sizes[j])
        {
            Parcel p;
            if (!(file >> p.id)) break;

            file.ignore(1000, ',');
            getline(file, p.sender, ',');
            getline(file, p.receiver, ',');
            getline(file, p.destination, ',');
            file >> p.weight;
            file.ignore(1000, ',');
            getline(file, p.status);

            root = avlInsert(root, p);
        }

        file.close();

        int n = avlCount;
        if (n == 0) continue;

        auto start = high_resolution_clock::now();

        for (int i = 0; i < 3000; i++)
        {
            Parcel p;
            p.id = 900000 + i;
            p.sender = "Test";
            p.receiver = "Test";
            p.destination = "Test";
            p.weight = 10;
            p.status = "Pending";
            root = avlInsert(root, p);
        }

        for (int i = 0; i < 4000; i++)
        {
            int id = (i % n) + 1;
            Node* current = root;

            while (current != NULL && current->data.id != id)
            {
                if (id < current->data.id)
                    current = current->left;
                else
                    current = current->right;
            }
        }

        for (int i = 0; i < 3000; i++)
            avlBenchmarkTraversal(root);

        auto end = high_resolution_clock::now();

        long long timeTaken =
            duration_cast<microseconds>(end - start).count();

        long long memory = avlCount * sizeof(Node);

        output << "AVL Tree," << n << ",10000,"
               << timeTaken << "," << memory << endl;
    }

    avlClear(root);
    root = NULL;
    avlCount = 0;
}