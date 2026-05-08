#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb(a) push_back(a)
#define pp pop_back
#define mp(a, b) make_pair(a, b)
int32_t main() {
	ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int tc, sm=0;
    cin >> tc;
    for (int _=1; _<=tc; _++) {
        int m, n, pos, rsm=0, lsm=0, rcnt=0, lcnt=0, rmax, lmin;
        char dir;
        cin >> m >> n;
        vector <pair <int, int> > v;
        for (int i=0; i<n; i++) {
            cin >> dir >> pos;
            v.pb(mp(pos, dir));
        }
        int x=0;
        while (x!=n && v[x].second=='L') {
            sm+=v[x].first-x-1;
            x++;
        }
        while (x!=n) {
            while (x!=n && v[x].second=='R') {
                rcnt++;
                rsm+=v[x].first;
                x++;
            }
            rmax=v[x-1].first;
            if (x==n) lmin=m+1;
            else lmin=v[x].first;
            while (x!=n && v[x].second=='L') {
                lcnt++;
                lsm+=v[x].first;
                x++;
            }
            int rmin=rmax-rcnt+1;
            sm+=((rmax+rmin)*rcnt)/2-rsm;
            int lmax=lmin+lcnt-1;
            sm+=lsm-((lmax+lmin)*lcnt)/2;
            sm+=(lmin-rmax-1)*max(rcnt, lcnt);
            rsm=0; lsm=0; rcnt=0; lcnt=0;
        }
    }
    cout << sm << "\n";
}