// Mae Schweller
// Comsc-210 lab 37

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

int sum_ascii(string);

int main() {
    // testing code
    /*string input;
    cout << "enter string to sum ascii of: ";
    cin >> input;
    cout << "the sum of ascii characters in " << input << " is " << sum_ascii(input) << endl;*/

    ifstream inFile("lab-37-data-3.txt");

    if (!inFile) {
        cout << "File could not be opened\n";
        return -1;
    }

    int totalSum = 0;
    string currentStr;
    inFile >> currentStr;
    while (!inFile.eof()) {
        totalSum += sum_ascii(currentStr);
        inFile >> currentStr;
    }

    cout << "Total of all ascii is " << totalSum << endl;

    return 0;
}

int sum_ascii(string str) {
    int sum = 0;
    for (int i = 0; i < str.size(); ++i) {
        char currentChar = str.at(i);
        sum += (int) currentChar;
    }
    return sum;
}

/* 
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/
