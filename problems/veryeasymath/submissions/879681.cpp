#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

string addOne(string s) {
    if (s == "-1") return "0";
    
    if (s[0] == '-') {
        // Negative case: -X + 1 is -(X - 1)
        int i = s.length() - 1;
        while (i >= 1) {
            if (s[i] > '0') {
                s[i]--;
                break;
            } else {
                s[i] = '9';
                i--;
            }
        }
        // Remove leading zero if necessary (e.g., -10 -> -09 -> -9)
        if (s.length() > 2 && s[1] == '0') {
            s.erase(1, 1);
        }
        return s;
    } else {
        // Positive case: X + 1
        int i = s.length() - 1;
        while (i >= 0) {
            if (s[i] < '9') {
                s[i]++;
                return s;
            } else {
                s[i] = '0';
                i--;
            }
        }
        return "1" + s;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N;
    if (!(cin >> N)) return 0;

    for (int i = 0; i < N; ++i) {
        string A;
        cin >> A;
        cout << addOne(A) << (i == N - 1 ? "" : " ");
    }
    cout << endl;

    return 0;
}
