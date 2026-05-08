#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,b=0;
    cin>>n;
    int a[n];
    deque<int> gaybriel;
    for (int i=0;i<n;i++) {
        cin>>a[i];
        if (a[i]==1) {
            cin>>b;
            gaybriel.push_back(b);
        }
        if (a[i]==2) {
            gaybriel.pop_back();
        }
        if (a[i]==3) {
            cout<<gaybriel.front()<<"\n";
            gaybriel.pop_front();
        }
    }
}