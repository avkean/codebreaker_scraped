#include <bits/stdc++.h>
using namespace std;
int t,n;
int a[200005];
int prv[200005], nxt[200005];
bool solve(int l, int r)
{
    if(l > r) return true;
    int i = l, j = r;
    while(i <= j)
    {
        if(prv[i] < l && nxt[i] > r) 
        {
            return (solve(l,i-1) && solve(i+1,r));
        }
        else if(prv[j] < l && nxt[j] > r) 
        {
            return(solve(l,j-1) && solve(j+1, r));
        }
        i++;
        j--;
    }
    return false;
}
int main() {
    cin>>t;
    while(t--)
    {
        cin>>n;
        unordered_map<int,int> mp;
        unordered_map<int,int> mp2;
        for(int i = 0; i < n; i++) 
        {
            cin>>a[i];
            mp[a[i]] = -1;
            mp2[a[i]] = -1;
        }
        for(int i = 0; i < n; i++)
        {
            if(mp[a[i]] != -1) prv[i] = mp[a[i]];
            else prv[i] = -1;
            mp[a[i]] = i;
        }
        for(int i = n-1; i >= 0; i--)
        {
            if(mp2[a[i]] != -1) nxt[i] = mp2[a[i]];
            else nxt[i] = n;
            mp2[a[i]] = i;
        }
        if(solve(0,n-1)) cout<<"non-boring\n";
        else cout<<"boring\n";
    }
    
}   
