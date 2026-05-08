// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	int n; cin >>  n;
    int a[n];
    for(int i = 0; i < n; i++)cin >> a[i];
   int l[n];
   int r[n];
   l[0]=a[0];
   r[n-1]=a[n-1];
  int cur = a[0];
   for(int i = 1;i<n;i++){
    cur = max(a[i], cur+a[i]);
    l[i]=max(l[i-1],cur);
   }
   cur=a[n-1];
   for(int i = n-2; i >= 0; i--){
    cur=max(a[i], cur+a[i]);
    r[i]=max(r[i+1],cur);
   }
   int ans = 0;
   for(int i=0;i<n-1;i++){
    ans=max(ans,l[i]+r[i+1]);
   }
  cout << ans;


}
