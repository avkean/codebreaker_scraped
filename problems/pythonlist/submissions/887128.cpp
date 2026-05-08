#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int a,c;
    cin>>a;
    int b[a];
    deque<int> gaybriel;
    for (int i=0;i<a;i++) {
        cin>>b[a];
        if (b[a]==1) {
            cin>>c;
            gaybriel.push_back(c);
        }
        if (b[a]==2) {
            if (gaybriel.size()>0) {
                cout<<gaybriel.back()<<"\n";
                gaybriel.pop_back();
            } else {
            cout<<"Empty"<<"\n";
            }
        }
    }
}