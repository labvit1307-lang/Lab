/*
 * Q1. Write a program in C++/Java to implement:
 *     a. Unipolar NRZ, Polar
 *     b. NRZ, NRZ Inverted, Bipolar Encoding
 *     c. Manchester Encoding and Differential Manchester Encoding.
 */

#include <iostream>
#include <string>
using namespace std;

int main() {
    string data;

    cout << "Enter the data bits: ";
    cin >> data;

    // Validate input
    for (char b : data) {
        if (b != '0' && b != '1') {
            cout << "Invalid data bits!" << endl;
            return 0;
        }
    }

    // 1. Unipolar NRZ
    cout << "\nUnipolar NRZ: ";
    for (char b : data) {
        if (b == '0')
            cout << "0 ";
        else
            cout << "+1 ";
    }

    // 2. Polar NRZ-L
    cout << "\nPolar NRZ-L: ";
    for (char b : data) {
        if (b == '0')
            cout << "-1 ";
        else
            cout << "+1 ";
    }

    // 3. Bipolar AMI
    cout << "\nBipolar Encoding (AMI): ";
    int last = -1;

    for (char b : data) {
        if (b == '0') {
            cout << "0 ";
        }
        else {
            last = -last;
            cout << last << " ";
        }
    }

    // 4. Manchester Encoding
    cout << "\nManchester Encoding: ";
    for (char b : data) {
        if (b == '0')
            cout << "H-L ";
        else
            cout << "L-H ";
    }

    // 5. Differential Manchester Encoding
    cout << "\nDifferential Manchester: ";
    int level = 1;

    for (char b : data) {
        // 0 = transition at beginning
        if (b == '0')
            level = -level;

        cout << (level == 1 ? 'H' : 'L');
        cout<<"-";
        // Mandatory transition in middle
        level = -level;
        cout << (level == 1 ? 'H' : 'L') << " ";
    }

    // 6. NRZ-Level
    cout << "\nNRZ-Level: ";
    for (char b : data) {
        if (b == '0')
            cout << "0 ";
        else
            cout << "1 ";
    }

    // 7. NRZ-Inverted (NRZ-I)
    cout << "\nNRZ-Inverted: ";
    int prev = 1;

    for (char b : data) {
        if (b == '1')
            prev = -prev;

        cout << prev << " ";
    }

    cout << endl;

    return 0;
}
