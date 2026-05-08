#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n; 
    vector<int> a(n);
    for(int i=0;i<n;i++) cin>>a[i];


    int pos=n-1;

    while(pos>0 && a[pos-1]>=a[pos]) pos--;
    while(pos>0 && a[pos-1]<=a[pos]) pos--;

    cout<<pos;
}