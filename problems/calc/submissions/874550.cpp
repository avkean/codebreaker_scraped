#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    int n;
    vector<int> x;
    cin>>n;
    for (int i=0;i<n;i++) {
        string s;
        cin>>s;
        if (s=="ADD") {
            int v;
            cin>>v;
            x.push_back(v);
        }
        else {
            if (x.empty()) {
                continue;
            }
            else {
                x.pop_back();
            }
        }
    }
    int s1=0;
    for (int i=0;i<x.size();i++) {
        s1+=x[i];
    }
    cout<<s1;
}