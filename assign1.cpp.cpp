// Build: g++ -std=c++17 main.cpp -o assignment
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string bits;
    cout << "Enter a binary string: ";
    cin >> bits;
    for (char bit : bits) {
        if (bit != '0' && bit != '1') {
            cerr << "Input must contain only 0 and 1.\n";
            return 1;
        }
    }

    vector<int> unipolar, polar, nrzi, bipolar, manchester, differential;
    int level = -1, last = 1, alternate = 1;
    for (char bit : bits) {
        int value = bit - '0';
        unipolar.push_back(value);
        polar.push_back(value ? 1 : -1);
        if (value) last = -last;             // NRZ-I: 1 causes a transition.
        nrzi.push_back(last);
        if (value) {
            bipolar.push_back(alternate);
            alternate = -alternate;
        } else {
            bipolar.push_back(0);
        }
        manchester.push_back(value ? 1 : -1); // 1: high then low.
        manchester.push_back(value ? -1 : 1);
        if (!value) level = -level;           // Differential Manchester: 0 changes at start.
        differential.push_back(level);
        level = -level;                       // Mid-bit transition.
        differential.push_back(level);
    }

    auto print = [](const string& name, const vector<int>& values) {
        cout << name << ": ";
        for (int value : values) cout << value << ' ';
        cout << '\n';
    };
    cout << "Levels are +1 (high), 0 (zero), and -1 (low).\n";
    print("Unipolar NRZ", unipolar);
    print("Polar NRZ", polar);
    print("NRZ-I", nrzi);
    print("Bipolar AMI", bipolar);
    print("Manchester", manchester);
    print("Differential Manchester", differential);
}
