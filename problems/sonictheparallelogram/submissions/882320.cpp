#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
	int a,b;
    cin>>a>>b;
    int d=b;
    int c[a];
    for (int i=0;i<a;i++) {
        cin>>c[i];
        d+=c[i];
        if (d<b) {
            cout<<"Run!";
            return 0;
        }
    }
    cout<<"Safe";
}
