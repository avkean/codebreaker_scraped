#include <bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define mp make_pair
#define vi vector<int>
#define fi first
#define se second
#define pii pair<int, pi>
#define ipii pair<int,pair<pi,int>>
#define t 

int N;
char arr[3000][3000];
int ans=0;
int pos[3000]; 

void solve() {
    cin>>N;REP(i,N)REP(j,N) {cin >> arr[i][j]; if(arr[i][j] == '1') pos[i] = j;}
    REP(i,N) {
        int minc = pos[i], maxc = pos[i];
        REP0(j,i,N) {
            minc = min(minc, pos[j]); maxc = max(maxc, pos[j]);
            if(abs(maxc - minc) == (j - i)) ans++;
        }
    }
    cout<<ans<<"\n";
    return;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}