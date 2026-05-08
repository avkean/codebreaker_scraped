#include <bits/stdc++.h>
using namespace std;
#define LL long long
int n ,s;
struct node
{
    int x ,y ,id;
}a[200005];
bool cmp(node a ,node b)
{
    return a.x < b.x;
}
int mx[200005];
int calc(int id)
{
    if(id == 1) return a[id].x;
    int far = max(calc(id - 1) ,mx[id - 2]);
    return max(min(far ,a[id].x) + a[id].y ,a[id].x);
}
int ans[200005];
int main()
{
    int t;
    cin>>t;
    while(t--) 
    {
        cin>>n>>s;
        for(int i = 1 ,x ,y ; i <= n ; ++i){
            cin>>x>>y;
            a[i] = (node){x ,y ,i};
            ans[i] = false;
        }
        sort(a + 1 ,a + 1 + n ,cmp);
        for(int i = 1 ; i <= n ; ++i){
            mx[i] = max(a[i].x + a[i].y ,mx[i - 1]);
        }
        for(int i = 1 ; i < n ; ++i){
            if(a[i].x + a[i].y >= s){
                ans[a[i].id] = true;
            }
        }
        if(calc(n) >= s) ans[a[n].id] = true;
        puts(ans[1] ? "YES" : "NO");
    }
    return 0;
}