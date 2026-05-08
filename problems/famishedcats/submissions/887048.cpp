// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	int n, x; cin>>n>>x;
    int a[n+2];int b[n+2];int v[n+2];
    for(int i = 1; i<=n;i++)cin >> a[i];
    for(int i = 1; i<=n;i++){cin >> b[i];v[i]=b[i];}
    int ans = n;int g = x;
    for(int i = 1; i<n;i++){
        g-=a[i];
        if(i<=n/2&&v[n-i+1]>v[i]){
            swap(v[n-i+1],v[i]);
        }
        g+=v[i];
        if(g<a[i+1]){
            ans=i;
            break;
        }
    }
    int swaps = 0;
    int ch[n+2];ch[1]=x-a[1];
    ch[0]=0;
    for(int i =2;i<=n;i++){
        ch[i]=ch[i-1]+b[i-1]-a[i];
    } 
    for(int i = ans+1;i<=n;i++)ch[i]=INT_MAX;
    priority_queue<int> pq;int prof = 0;
    for(int i = 1; i<=n/2+1;i++){
        while(!pq.empty() && min(ch[i], ch[n-i+2])+prof<0){
            prof += pq.top(); 
            pq.pop();
            swaps++;

        }
        ch[i]+=prof;if(n-i+2<=ans)ch[n-i+2]+=prof;
        if(b[n-i+1]>b[i])pq.push(b[n-i+1]-b[i]);
    }
   cout << ans <<" "<<swaps;

}
