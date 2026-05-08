#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int a,b;
    bool Pablle=false;
    cin>>a>>b;
    int c[a];
    int d[a];
    vector<int> pabble;
    vector<int> npabble;
    for (int i=0;i<a;i++) {
        cin>>c[i];
        cin>>d[i];
        if (c[i]==1 and d[i]<=b) {
            Pablle=true;
            pabble.push_back(d[i]);
        }else if (c[i]==0 && d[i]<=b) {
            npabble.push_back(d[i]);
        }
    }
    sort (pabble.begin(),pabble.end());
    sort (npabble.begin(), npabble.end());
    if (npabble.empty() && pabble.empty()) {
        cout<<"NA";
        return 0;
    }
    if (Pablle==true) {
        cout<<"Pan will buy a laptop made by ";
        cout<<"Papple that will cost him "<<pabble[0]<<".";
    } if (Pablle==false) {
        cout<<"Pan will buy a laptop not made by Papple ";
        cout<<"that will cost him "<<npabble[0]<<".";
    }
        
}