#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Function to add 1 to a string-based big integer
string addOne(string s) {
    if (s == "-1") return "0";
    
    if (s[0] == '-') {
        // Negative case: Subtract 1 from the absolute value
        // e.g., -23 + 1 = -(23 - 1) = -22
        string abs_val = s.substr(1);
        int n = abs_val.length();
        for (int i = n - 1; i >= 0; i--) {
            if (abs_val[i] > '0') {
                abs_val[i]--;
                break;
            } else {
                abs_val[i] = '9';
            }
        }
        // Remove leading zeros if any (e.g., -10 -> -09 -> -9)
        size_t first = abs_val.find_first_not_of('0');
        if (string::npos == first) return "0";
        return "-" + abs_val.substr(first);
    } else {
        // Positive case: Standard addition
        int n = s.length();
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] < '9') {
                s[i]++;
                return s;
            } else {
                s[i] = '0';
            }
        }
        return "1" + s; // Case like 99 -> 100
    }
}

int main() {
    // Fast I/O is mandatory for 5x10^5 inputs
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;

    string A;
    for (int i = 0; i < N; ++i) {
        cin >> A;
        cout << addOne(A) << (i == N - 1 ? "" : " ");
    }

    return 0;
}
