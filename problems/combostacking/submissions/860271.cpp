#include<bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int n,k,c;
    cin>>n>>k>>c;
    int score=k*(k+1)/2;
    if(c==1) //min score
    {
        cout<<score;
        return 0;
    }
    else //max score
    {
        n -= k;
        score *= n/(1+k) + 1;
        n %= (1+k);
        n--;
        score += n*(n+1)/2;
        cout<<score;
    }
}
