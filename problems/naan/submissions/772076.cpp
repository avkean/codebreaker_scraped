#include <bits/stdc++.h>
using namespace std;

#define int long long

#define mp make_pair
#define f first
#define s second
#define INF (LLONG_MAX-100)
typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;

typedef pair<double, pipi> seg;

void solve(){
    int n, l;
    cin >> n >> l;
    int v[n+2][l+2];
    int v_pref[n+2][l+2];

    for(int i = 1; i <= n; i++) for(int j = 1; j <= l; j++) {cin >> v[i][j]; v[i][j] *= n;}
    for(int i = 1; i <= n; i++){
        for(int j = 0; j  <= l; j++){
            if(j == 0) v_pref[i][j] = 0;
            else{
                v_pref[i][j] = v_pref[i][j-1] + v[i][j];
            }
        }
    }

    


    priority_queue<seg, vector<seg>, greater<seg> > pq;

    for(int i = 1; i <= n; i++){
        for(int j = 1; j <= n; j++){
            int tar = v_pref[i][l]/n * j;
            int ind = lower_bound(v_pref[i], v_pref[i]+(l+1), tar)-v_pref[i];
            int den = v[i][ind];
            int num = den - (v_pref[i][ind]-tar);
            //num /= n;
            //den /= n;
            num += (ind-1)*den;
            double val = double(num) / double(den);
            pq.push(mp(val, mp(mp(num, den), mp(i, j))));
        }   
    }

    int pos = 1;
    vector<int> ord;
    vector<bool> taken(n+2, false);


    while(not pq.empty()){
        seg curr = pq.top();
        pq.pop();
        if(curr.s.s.s < pos) continue;
        if(taken[curr.s.s.f]) continue;

        if(pos != n) cout << curr.s.f.f << " " << curr.s.f.s << '\n';
        ord.push_back(curr.s.s.f);
        taken[curr.s.s.f] = true;
        pos++;
        
    }

    for(int it: ord) cout << it << ' ';
    cout << '\n';
}

signed main(){

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int t;
    //cin >> t;
    //int cnt = 1;
    t = 1;
    
    while(t--){
        solve();
    }
    
}