#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int n,c;
    map<string,int> x;
    cin>>n;
    for (int i=0;i<n;i++) {
        string v1;
        int v2;
        cin>>v1>>v2;
        x[v1]=v2;
    }
    cin>>c;
    int s1=0;
    for (int i=0;i<c;i++) {
        string s2;
        cin>>s2;
        s1+=x[s2];  
    }
    cout<<s1/c;
}