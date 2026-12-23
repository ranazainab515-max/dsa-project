
#include <iostream>
#include <fstream>
using namespace std;

int main()
{
    ofstream file("Dataset/parcels.csv");

    if (!file)
    {
        cout << "File could not be created!";
        return 0;
    }

    string names[] = {
        "Ali", "Ahmed", "Sara", "Ayesha", "Usman",
        "Hassan", "Zain", "Fatima", "Hamza", "Noor"
    };

    string cities[] = {
        "Islamabad", "Lahore", "Karachi", "Peshawar",
        "Quetta", "Multan", "Faisalabad", "Sialkot"
    };

    string statuses[] = {
        "Pending", "Shipped", "Delivered", "InTransit"
    };

    file << "trackingID,sender,receiver,destination,weight,status\n";

    for (int i = 1; i <= 50000; i++)
    {
        file << i << ","
             << names[i % 10] << ","
             << names[(i + 3) % 10] << ","
             << cities[i % 8] << ","
             << (i % 20 + 1) << ","
             << statuses[i % 4] << "\n";
    }

    file.close();

    cout << "50,000 parcel records generated successfully!";

    return 0;
}