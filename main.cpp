// Mae Schweller
// Comsc-210 lab 37

#include <iostream>
#include <string>
using namespace std;

int sum_ascii(string);

int main() {
    string input;
    cout << "enter string to sum ascii of: ";
    cin >> input;
    cout << "the sum of ascii characters in " << input << " is " << sum_ascii(input) << endl;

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
