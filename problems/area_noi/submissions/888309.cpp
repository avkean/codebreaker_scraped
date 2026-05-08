#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    int a,b;
    cin >> n;
    vector<int> pick;
    for (int i = 0; i < n; i++){
        cin >> a >> b;
        pick.push_back(a*b);
    }
    cout << *max_element(pick.begin(), pick.end());
}