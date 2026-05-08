#include <bits/stdc++.h>
using namespace std;
const int N=505;

int n;
double l,a[N],b[N];
vector <double> dp;
vector <int> vec;

bool cmp(int x,int y){
    return a[x]>a[y];
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> l >> n;
    for(int i=1;i<=n;i++){
        double t,v;
        cin >> t >> v;
        a[i]=l/v+t;
        b[i]=t;
        //cout << a[i] << " ";
    }
    for(int i=1;i<=n;i++) vec.push_back(i);
    sort(vec.begin(),vec.end(),cmp);
    for(int i:vec){
        if(dp.empty() || dp.back()<b[i]) dp.push_back(b[i]);
        else{
            int idx=lower_bound(dp.begin(),dp.end(),b[i])-dp.begin();
            dp[idx]=b[i];
        }
    }
    cout << dp.size();
}