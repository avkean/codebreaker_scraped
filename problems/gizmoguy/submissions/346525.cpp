// livin' for the hope of it all

#include <iostream>
#include <algorithm>
#include <cstdint>
#include <vector>
#define int long long
using namespace std;

const int N=1000013;
int n, m;
int t[N];
int pos=0, neg=0, ans=INT64_MAX;
vector<int> s;

signed main()
{
    cin>>n>>m;
    for (int a=1; a<=n; a++)
    {
        cin>>t[a];
        s.push_back((t[a]-t[a-1]+m)%m);
        pos+=(t[a]-t[a-1]+m)%m;
    }
    sort(s.begin(), s.end(), greater<int>());
    for (auto a:s)
    {
        pos-=a;
        neg+=m-a;
        ans=min(ans, max(pos, neg));
    }
    cout<<ans<<endl;
    return 0;
}