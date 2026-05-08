#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int a,c=0;
    cin>>a;
    int d[a];
    vector<int> b;
    for (int i=0;i<a;i++) {
        cin>>d[i];
        if (d[i]%2==1) {
            b.push_back(d[i]);
        }
    }
    for (int i=0;i<b.size();i++) {
            cout<<b[i]<<" ";
    }
}