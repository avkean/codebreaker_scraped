#include <bits/stdc++.h>
using namespace std;
int st[100005][17];
int a[100005];
int lg2[100005];
int qry(int l, int r)
{
    int d = lg2[r-l+1];
    return(min(st[l][d], st[r-(1<<(d))+1][d]));
}
int main() {
	// your code goes here
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
    int n,q;
    cin>>n>>q;
    for(int i = 1; i <= n; i++) 
    {
        cin>>a[i];
        st[i][0] = a[i];
    }
	
	lg2[1] = 0;
    for(int i = 2; i <= n; i++)
    {
        lg2[i] = lg2[i/2] + 1;
    }
    
	int k = lg2[n];
    for(int i = 1; i <= k; i++)
    {
        for(int j = 1; j + (1<<i) - 1 <= n; j++)
        {
            st[j][i] = min(st[j][i-1], st[j+(1<<(i-1))][i-1]);
        }
    }
    
    while(q--)
    {
        int l,r;
        cin>>l>>r;
        cout<<qry(l,r)<<"\n";
    }
}
