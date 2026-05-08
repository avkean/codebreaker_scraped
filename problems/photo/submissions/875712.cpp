/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main()
{
    int n, k; cin >> n >> k;
    vector<pair<int, int>> vp;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < k; j++){
            int c; cin >> c;
            vp.push_back({c, i});
        }
    }
    sort(vp.begin(),vp.end());
    vector<int>v(n,-1);
    int check=0;
    int ans = LLONG_MAX/20;
    multiset<int> m;
    for(int i = 0; i < vp.size();i++){
        int a = vp[i].first, idx = vp[i].second;
        if(v[idx]==-1){
            check++;
        }
        if(v[idx]!=-1){
            m.erase(v[idx]);
        }
        v[idx]=a;
        m.insert(a);
        if(check==n){
            ans = min(ans,*m.rbegin()-*m.begin());;
        }
        
        
    }
    cout << ans;
    return 0;
}