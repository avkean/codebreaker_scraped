#include <bits/stdc++.h>
using namespace std;
pair<int,pair<int,int>> v[200005];
bool cmp(pair<int,pair<int,int>> x, pair<int,pair<int,int>> y)
{
    long long cmd = lcm(1LL*x.second.first, 1LL*y.second.first);
    long long ax = x.first * (cmd / (x.second.first));
	long long bx = y.first * (cmd / (y.second.first));
    if(ax == bx) return (x.second.second < y.second.second);
    return(ax < bx);
}

signed main() {
	// your code goes here
    int n;
    cin>>n;
    long long cmd = 1;
    for(int i = 0; i < n; i++)
    {
        cin>>v[i].first>>v[i].second.first;
        v[i].second.second = i;
    }
    stable_sort(v, v+n, cmp);
    for(int i = 0; i < n; i++) cout<<v[i].first<<" "<<v[i].second.first<<endl;
    
}
