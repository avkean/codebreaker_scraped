#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	// your code goes here
    int q;
    cin>>q;
    deque<pair<int,int>> qu;
    while(q--)
    {
        int t;
        cin>>t;
        if(t == 1)
        {
            int x,y;
            cin>>x>>y;
            qu.push_back({x,y});
        }else if(t == 2)
        {
            int cnt,x,y;
            cin>>cnt;
            long long ans = 0;
            while(cnt > 0)
            {
                x = qu.front().first, y = qu.front().second;
                qu.pop_front();
                ans += x*y;
                cnt -= y;
            }
            if(cnt < 0)
            {
                ans -= abs(cnt) * x;
                qu.push_front({x, abs(cnt)});
            }
            cout<<ans<<endl;
        }
    }
}
