#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int n,s1=0,s2=0;
    cin>>n;
    for (int i=0;i<n;i++) {
        int v;
        cin>>v;
        if (v%2==0) {
            s1++;
        }
        else {
            s2++;
        }
    }
    cout<<s1*s2;
}