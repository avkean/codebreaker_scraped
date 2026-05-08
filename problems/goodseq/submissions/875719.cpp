#include <bits/stdc++.h>
using namespace std;

int main() {
    int x;
    cin >> x;

    unordered_map<long long, long long> freq;
    long long y;

    for (int i = 0; i < x; i++) {
        cin >> y;
        freq[y]++;
    }

    long long z = 0;

    for (auto& [value, count] : freq) {
        if (count < value) {
            z += count;          
        } else {
            z += (count - value); 
        }
    }

    cout << z;
}