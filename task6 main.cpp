
#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

int main()
{
    int grade;
    int deletedGrade;
    int count = 0;

    // Step 1: Create file and write five grades
    ofstream outFile("grades.txt");

    if (!outFile)
    {
        cout << "Error creating file!";
        return 1;
    }

    cout << "Enter 5 grades: " << endl;

    for (int i = 0; i < 5; i++)
    {
        cin >> grade;
        outFile << grade << endl;
    }

    outFile.close();

    // Step 2: Read and print grades
    ifstream inFile("grades.txt");

    if (!inFile)
    {
        cout << "Error opening file!";
        return 1;
    }

    cout << "\nGrades before deletion:" << endl;

    while (inFile >> grade)
    {
        cout << grade << endl;
    }

    inFile.close();

    // Step 3: Ask user for grade to delete
    cout << "\nEnter grade to delete: ";
    cin >> deletedGrade;

    ifstream originalFile("grades.txt");
    ofstream tempFile("temp.txt");

    if (!originalFile || !tempFile)
    {
        cout << "Error opening files!";
        return 1;
    }

    while (originalFile >> grade)
    {
        if (grade != deletedGrade)
        {
            tempFile << grade << endl;
        }
        else
        {
            count++;
        }
    }

    originalFile.close();
    tempFile.close();

    // Step 4: Replace original file
    if (remove("grades.txt") != 0)
    {
        cout << "Error deleting original file!";
        return 1;
    }

    if (rename("temp.txt", "grades.txt") != 0)
    {
        cout << "Error replacing file!";
        return 1;
    }

    if (count > 0)
        cout << "\nGrade deleted successfully!" << endl;
    else
        cout << "\nGrade not found!" << endl;

    // Print grades after deletion
    ifstream finalFile("grades.txt");

    cout << "\nGrades after deletion:" << endl;

    while (finalFile >> grade)
    {
        cout << grade << endl;
    }

    finalFile.close();

    return 0;
}
