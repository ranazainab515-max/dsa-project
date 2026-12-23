#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include "../Parcel.h"
using namespace std;
using namespace chrono;

Parcel arr[53000];
int arrayCount = 0;

void arrayLoadData()
{
    ifstream file("Dataset/parcels.csv");

    if (!file)
    {
        cout << "File not found!\n";
        return;
    }

    string heading;
    getline(file, heading);

    arrayCount = 0;

    while (arrayCount < 50000 && file >> arr[arrayCount].id)
    {
        file.ignore(1000, ',');
        getline(file, arr[arrayCount].sender, ',');
        getline(file, arr[arrayCount].receiver, ',');
        getline(file, arr[arrayCount].destination, ',');

        file >> arr[arrayCount].weight;
        file.ignore(1000, ',');
        getline(file, arr[arrayCount].status);

        arrayCount++;
    }

    file.close();
    cout << arrayCount << " Parcels Loaded!\n";
}

void arrayInsertParcel()
{
    if (arrayCount >= 53000)
    {
        cout << "Array is full!\n";
        return;
    }

    cout << "Enter ID: ";
    cin >> arr[arrayCount].id;
    cout << "Enter Sender: ";
    cin >> arr[arrayCount].sender;
    cout << "Enter Receiver: ";
    cin >> arr[arrayCount].receiver;
    cout << "Enter Destination: ";
    cin >> arr[arrayCount].destination;
    cout << "Enter Weight: ";
    cin >> arr[arrayCount].weight;
    cout << "Enter Status: ";
    cin >> arr[arrayCount].status;

    arrayCount++;
    cout << "Parcel Added!\n";
}

void arraySearchParcel()
{
    int id;

    cout << "Enter ID to search: ";
    cin >> id;

    auto start = high_resolution_clock::now();

    int position = -1;

    for (int i = 0; i < arrayCount; i++)
    {
        if (arr[i].id == id)
        {
            position = i;
            break;
        }
    }

    auto end = high_resolution_clock::now();

    long long timeTaken =
        duration_cast<microseconds>(end - start).count();

    if (position != -1)
    {
        cout << "\nParcel Found!\n";
        cout << "Sender: " << arr[position].sender << endl;
        cout << "Receiver: " << arr[position].receiver << endl;
        cout << "Destination: " << arr[position].destination << endl;
        cout << "Weight: " << arr[position].weight << endl;
        cout << "Status: " << arr[position].status << endl;
    }
    else
        cout << "Parcel Not Found!\n";

    cout << "Search Time: " << timeTaken << " microseconds\n";
}

void arrayDisplayParcel()
{
    for (int i = 0; i < arrayCount; i++)
    {
        cout << "\nID: " << arr[i].id;
        cout << "\nSender: " << arr[i].sender;
        cout << "\nReceiver: " << arr[i].receiver;
        cout << "\nDestination: " << arr[i].destination;
        cout << "\nWeight: " << arr[i].weight;
        cout << "\nStatus: " << arr[i].status << endl;
    }
}

void arrayMemory()
{
    cout << "\nTime Complexity:";
    cout << "\nInsertion: O(1)";
    cout << "\nSearch: O(n)";
    cout << "\nTraversal: O(n)";
    cout << "\nSpace Complexity: O(n)";

    cout << "\nEstimated Memory: "
         << arrayCount * sizeof(Parcel) << " bytes";
}

// Benchmark Function

void benchmarkArray(ofstream& file)
{
    int sizes[3] = {10000, 25000, 50000};

    for (int k = 0; k < 3; k++)
    {
        arrayLoadData();

        int n = sizes[k];

        if (arrayCount < n)
        {
            cout << "\nNot enough dataset records!";
            return;
        }

        arrayCount = n;

        auto start = high_resolution_clock::now();

        // 3000 Insertions
        for (int i = 0; i < 3000; i++)
        {
            arr[arrayCount].id = 900000 + i;
            arr[arrayCount].weight = 1;
            arr[arrayCount].sender = "Test";
            arr[arrayCount].receiver = "Test";
            arr[arrayCount].destination = "Test";
            arr[arrayCount].status = "Pending";

            arrayCount++;
        }

        // 4000 Searches
        for (int i = 0; i < 4000; i++)
        {
            int id = arr[i % n].id;

            for (int j = 0; j < arrayCount; j++)
            {
                if (arr[j].id == id)
                    break;
            }
        }

        // 3000 Traversals
        for (int i = 0; i < 3000; i++)
        {
            for (int j = 0; j < arrayCount; j++)
            {
                int x = arr[j].id;
            }
        }

        auto end = high_resolution_clock::now();

        long long timeTaken =
            duration_cast<microseconds>(end - start).count();

        file << "Array," << n << ",10000,"
             << timeTaken << ","
             << arrayCount * sizeof(Parcel) << "\n";
    }
}

void arrayMenu()
{
    int choice;

    arrayLoadData();

    do
    {
        cout << "\n1. Insert Parcel";
        cout << "\n2. Search Parcel";
        cout << "\n3. Display Parcels";
        cout << "\n4. Time and Space Complexity";
        cout << "\n5. Back";

        cout << "\nEnter Choice: ";
        cin >> choice;

        if (choice == 1)
            arrayInsertParcel();
        else if (choice == 2)
            arraySearchParcel();
        else if (choice == 3)
            arrayDisplayParcel();
        else if (choice == 4)
            arrayMemory();

    } while (choice != 5);
}