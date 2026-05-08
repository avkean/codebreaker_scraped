#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb(a) push_back(a)
#define pp pop_back
#define mp(a, b) make_pair(a, b)
int32_t main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int a[26];
    for (int i=0; i<26; i++) cin >> a[i];
    string s; 
    cin >> s;
    int n=s.size(), v[n+1], psum[n+1], sm=0;
    psum[0]=0;
    map <int, int> m[26];
    for (int i=0; i<n; i++) {v[i+1]=s[i]-'a'; psum[i+1]=psum[i]+a[v[i+1]]; if (!a[v[i+1]]) sm++;}
    for (int i=0; i<n; i++) {sm+=m[v[i+1]][psum[i+1]]; m[v[i+1]][psum[i]]++;}
    cout << sm << "\n";
    return 0;
}