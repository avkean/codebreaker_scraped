#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,m;cin>>n>>m;
    int a[n],b[m];
    for (int i=0;i<n;i++) cin>>a[i];
    for (int i=0;i<m;i++) cin>>b[i];
    sort(a,a+n); sort(b,b+m);
    int lo=0, hi=1e9, mid, min=1e9;
    while (lo<=hi) {
        mid = (lo+hi)/2;
        int j=0;
        bool valid=true;
        for (int i=0;i<n;i++) {
            if (j==m) {
                valid=false;
                break;
            }
            while (abs(a[i]-b[j])>mid) {
                j++;
                if (j==m) {
                    valid=false;
                    break;
                }
            }
            j++;
        }
        if (valid) { 
            hi=mid-1;
            if (mid<min) min=mid;
        }
        else {
            lo=mid+1;
        }
    }
    cout<<min;
    return 0;
}