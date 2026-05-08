#include <bits/stdc++.h>
using namespace std;
#define int long long 

signed main() {
    int n, sum = 0, x; cin >> n;
    priority_queue<int, vector<int>, greater<int>> rest;
    deque<int> temp;
    for (int i = 0;i<n;i++) {
        cin >> x;
        temp.push_back(x);
    }
    for (int i = 0;i<n;i++) {
        cin >> x;
        rest.push(temp.front());
        temp.pop_front();
        if (x == 1) {
            rest.pop();
        }
    }
    x = rest.size();
    for (int i = 0;i<x;i++) {
        sum += rest.top();
        rest.pop();
    }
    cout << sum;
}