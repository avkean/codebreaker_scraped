#include <bits/stdc++.h>
using namespace std;
struct def
{
    int l;
    int r;
    int c;
} a[25];
struct spell
{
    int l;
    int r;
    int p;
    int cost;
} b[25];
int main() {
	// your code goes here
    int n,m;
    cin>>n>>m;
    for(int i = 0; i < n; i++)
    {
        cin>>a[i].l>>a[i].r>>a[i].c;
    }
    for(int i = 0; i < m; i++)
    {
        cin>>b[i].l>>b[i].r>>b[i].p>>b[i].cost;
    }
    long long ans = 1e18;
    for(int bm = 0; bm < (1<<m); bm++)
    {
        long long cost = 0;
        vector<int> arr(105,0);
        for(int i = 0; i < m; i++)
        {
            if((bm & (1<<i)) > 0)
            {
                for(int j = b[i].l; j <= b[i].r; j++)
                {
                    arr[j] += b[i].p;
                }
                cost += b[i].cost;
            }
        }
        bool check = true;
        for(int i = 0; i < n; i++)
        {
            for(int j = a[i].l; j <= a[i].r; j++)
            {
                if(arr[j] < a[i].c)
                {
                    check = false;
                    break;
                }
            }
        }
        if(check) ans = min(ans, cost);
    }
    cout<<ans;
}
