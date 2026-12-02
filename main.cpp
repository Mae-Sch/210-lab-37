// Mae Schweller
// Comsc-210 lab 37

#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
#include <iomanip>
using namespace std;

int gen_hash_index(string);

int main() {
    // testing code
    /*string input;
    cout << "enter string to sum ascii of: ";
    cin >> input;
    cout << "the sum of ascii characters in " << input << " is " << sum_ascii(input) << endl;*/

    map<int, list<string>> hash_table;

    ifstream inFile("lab-37-data-3.txt");

    if (!inFile) {
        cout << "File could not be opened\n";
        return -1;
    }

    // reads each code into the hashmap, with the sum of its ascii codes as the index
    string currentStr;
    inFile >> currentStr;
    while (!inFile.eof()) {
        int hashIndex = gen_hash_index(currentStr);

        if (hash_table.find(hashIndex) == hash_table.end()) {
            //cout << "ruff";
            list<string> newList = {currentStr};
            hash_table.insert({hashIndex, newList});
        } else {
            // gets current list at that hash index,
            // appends the current string
            // then replaces the list in the hash table with new list
            //cout << "meow";
            list<string> prevList = hash_table.at(hashIndex);
            prevList.push_back(currentStr);

            // for debugging
            for (auto i : prevList) {
            cout << i << ", ";
            }
            cout << endl;

            hash_table.insert({hashIndex, prevList});
        }
        inFile >> currentStr;
    }

    int num = 0;
    cout << setw(3) << "# " << setw(16) << "Key" << setw(16) << "Codes\n";
    for (auto it : hash_table) {
        ++num;
        if (num > 100) {
            break;
        }
        cout << setw(3) << num << ":";
        cout << setw(16) << it.first << setw(16);

        for (auto i : it.second) {
            cout << i << ", ";
        }
        cout << endl;
    
    }
    cout << endl;

    return 0;
}

int gen_hash_index(string str) {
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
