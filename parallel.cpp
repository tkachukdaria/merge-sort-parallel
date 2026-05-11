#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <thread>
#include <chrono>

#include "student.h"

using namespace std;

vector<Student> loadStudents(const string& filename)
{
    vector<Student> students;

    ifstream file(filename);

    string line;

    while (getline(file, line))
    {
        stringstream ss(line);

        string value;

        vector<string> tokens;

        while (getline(ss, value, ','))
        {
            tokens.push_back(value);
        }

        Student s(
            stoi(tokens[0]),
            tokens[1],
            tokens[2],
            tokens[3],
            stod(tokens[4]),
            stoi(tokens[5]),
            stoi(tokens[6])
        );

        students.push_back(s);
    }

    return students;
}

void merge(
    vector<Student>& arr,
    int left,
    int mid,
    int right
)
{
    int n1 = mid - left + 1;

    int n2 = right - mid;

    vector<Student> leftArr(n1);

    vector<Student> rightArr(n2);

    for (int i = 0; i < n1; i++)
    {
        leftArr[i] = arr[left + i];
    }

    for (int i = 0; i < n2; i++)
    {
        rightArr[i] = arr[mid + 1 + i];
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < n1 && j < n2)
    {
        if (leftArr[i] <= rightArr[j])
        {
            arr[k] = leftArr[i];

            i++;
        }
        else
        {
            arr[k] = rightArr[j];

            j++;
        }

        k++;
    }

    while (i < n1)
    {
        arr[k] = leftArr[i];

        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = rightArr[j];

        j++;
        k++;
    }
}

void sequentialMergeSort(
    vector<Student>& arr,
    int left,
    int right
)
{
    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    sequentialMergeSort(arr, left, mid);

    sequentialMergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

void parallelMergeSort(
    vector<Student>& arr,
    int left,
    int right,
    int depth
)
{
    if (left >= right)
    {
        return;
    }

    int mid = left + (right - left) / 2;

    if (depth > 0)
    {
        thread leftThread(
            parallelMergeSort,
            ref(arr),
            left,
            mid,
            depth - 1
        );

        thread rightThread(
            parallelMergeSort,
            ref(arr),
            mid + 1,
            right,
            depth - 1
        );

        leftThread.join();

        rightThread.join();
    }
    else
    {
        sequentialMergeSort(arr, left, mid);

        sequentialMergeSort(arr, mid + 1, right);
    }

    merge(arr, left, mid, right);
}

bool isSorted(const vector<Student>& arr)
{
    for (size_t i = 1; i < arr.size(); i++)
    {
        if (arr[i].rating < arr[i - 1].rating)
        {
            return false;
        }
    }

    return true;
}

int main()
{
    vector<Student> students =
        loadStudents("students.csv");

    int depth = 8;

    auto start =
        chrono::high_resolution_clock::now();

    parallelMergeSort(
        students,
        0,
        students.size() - 1,
        depth
    );

    auto end =
        chrono::high_resolution_clock::now();

    auto duration =
        chrono::duration_cast<
            chrono::milliseconds
        >(end - start);

    cout << "\nParallel time: "
         << duration.count()
         << " ms\n";

    if (isSorted(students))
    {
        cout << "Sorted correctly\n";
    }

    return 0;
}