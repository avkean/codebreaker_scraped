#include <bits/stdc++.h>
using namespace std;
bool cmp(string a, string b) {
    if (a.size() != b.size()) {
        return a.size() < b.size();
    } else {
        return a < b;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector <string> arr(N);
    for (int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    sort(arr.begin(), arr.end(), cmp);
    for (int i = 0; i < N; i++) {
        cout << arr[i] << " ";
    }
    return 0;
}