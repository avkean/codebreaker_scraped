#include <bits/stdc++.h>
using namespace std;
map<pair<int,int>,int> mp;
int cnt;
int ans[500005];
pair<int,int> a[500005];
void solve(int l, int r, int lv, int rv)
{
    int d = mp[{lv,rv}];
    ans[d] = cnt;
    cnt--;
    if(d < r)
    {
        solve(d+1, r, d, rv);
    }
    if(l < d)
    {
        solve(l, d-1, lv, d); 
    }
}
int main() {
	int n;
	cin>>n;
    for(int i = 1; i <= n; i++)
    {
        int l,r;
        cin>>l>>r;
        a[i] = {l,r};
        mp[{l,r}] = i;
    }
    cnt = n;
    solve(1, n, -1,-1);
    for(int i = 1; i <= n; i++) cout<<ans[i]<<" ";
    
}
