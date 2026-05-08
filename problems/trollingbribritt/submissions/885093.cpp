#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
	int a,c=0;
    cin>>a;
    int b[a];
    deque<int> gaybriel;
    for (int i=0;i<a;i++) {
        cin>>b[i];
        if (b[i]==1) {
            cin>>c;
            gaybriel.push_back(c);
            c=0;
        }
        if (b[i]==2) {
            if (!gaybriel.empty()) {
                gaybriel.pop_front();
            }

        }
        if (b[i]==3) {
            cin>>c;
            if (c > gaybriel.size()) {
                cout<<-1<<"\n";
            }
            else {
                cout<<gaybriel[c-1]<<"\n";
            }
        }
    }
}