
#include <iostream>
#include <fstream>
using namespace std;

void benchmarkArray(ofstream& output);
void benchmarkLinkedList(ofstream& output);
void benchmarkAVL(ofstream& output);

void runBenchmark()
{
    ofstream output("Results/benchmark.csv");

    if (!output)
    {
        cout << "File could not be created!";
        return;
    }

    output << "Structure,Records,Operations,Time(us),EstimatedMemory(bytes)\n";

    benchmarkArray(output);
    benchmarkLinkedList(output);
    benchmarkAVL(output);

    output.close();

    cout << "\nBenchmark Completed!";
    cout << "\nResults saved in Results/benchmark.csv\n";
}