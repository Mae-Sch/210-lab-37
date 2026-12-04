// Mae Schweller
// Comsc-210 lab 38

#include <iostream>
#include <string>
#include <fstream>
#include <map>
#include <list>
#include <iomanip>
using namespace std;

int gen_hash_index(string);

int main() {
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
            hash_table.at(hashIndex).push_back(currentStr);
        }
        inFile >> currentStr;
    }

    // declarations used in switch-case loop
    int num = 0;
    char choice;
    const string MENU = ("P - print first 100 entries\nS - search for key\nA - add a key\nR - remove a key\nM- modify a key\nE - exit\n");
    string inputCode;
    bool found;

    // start of menu
    cout << MENU << "choice: ";
    cin >> choice;
    // accounts for E being exit
    while (choice != 'E') {
        int num = 0;
        switch(choice) {
            case 'P':
                // prints first 100 keys
                cout << setw(3) << "# " << setw(16) << "Hash" << setw(16) << "Strings\n";
                for (auto it : hash_table) {
                    for (auto i : it.second) {
                    ++num;
                    if (num > 100) {
                        break;
                    }
                    cout << setw(3) << num << ":";
                    cout << setw(16) << it.first << setw(16);
                    cout << i << endl;
                    }
                }
    cout << endl;
            break;
            case 'S':
                cout << "enter key to search for: ";
                cin >> inputCode;
                found = false;
                for (auto it : hash_table) {
                    for (auto i : it.second) {
                        if (i == inputCode) {
                            cout << "\nstring " << inputCode << " is at hash " << it.first << endl << endl;
                            found = true;
                        }
                    }
                }
                if (found == false)
                    cout << "\nstring " << inputCode << " could not be found\n\n";
            break;
            case 'A':
                cout << "enter key to add: ";
                cin >> inputCode;
                found = false;
                // checks if code is already in table by iterating through list at hash index
                /*if (hash_table.find(gen_hash_index(inputCode)) != hash_table.end()) {
                    auto hashIt = hash_table.find(gen_hash_index(inputCode));
                    // if input code is in list at hash index, code is found
                    if (find(hashIt.second.begin(), hashIt.second.end(), inputCode) == hashIt.second.end())
                        found = true;
                }*/

                if (found == true) {
                    cout << "\nstring " << inputCode << " is already in the table\n\n";
                } else {
                    int hashIndex = gen_hash_index(inputCode);
                    if (hash_table.find(hashIndex) == hash_table.end()) {
                        list<string> newList = {inputCode};
                        hash_table.insert({hashIndex, newList});
                    } else {
                        hash_table.at(hashIndex).push_back(inputCode);
                    }
                }
            break;
            case 'R':
                cout << "enter key to remove: ";
                cin >> inputCode;
                found = false;
                for (auto it : hash_table){
                    for (auto i : it.second) {
                        if (i == inputCode) {
                            it.second.remove(inputCode);
                            cout << "\nstring " << inputCode << " removed\n\n";
                            found = true;
                            break;
                        }
                        if (found)
                            break;
                    }
                }
                if (!found) {
                    cout << "\nstring " << inputCode << " was not in the table\n\n";
                }
            break;
            case 'M':
                cout << "enter key you would like to modify: ";
                cin >> inputCode;
                found = false;
                for (auto it : hash_table) {
                    for (auto i : it.second) {
                        if (i == inputCode) {
                            found = true;
                            cout << "enter key you would like to replcae it with: ";
                            cin >> inputCode;
                            i = inputCode;
                            break;
                        }
                        if (found)
                            break;
                    }
                }
                if (!found)
                    cout << "\nstring " << inputCode << " not in table\n\n";
            break;
            default:
            cout << "\n\ninvalid choice. Try again.\n\n";
        }
        cout << MENU << "choice: ";
        cin >> choice;
    }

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
