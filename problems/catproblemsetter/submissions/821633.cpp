#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define pii pair<ll, ll>
#define fi first
#define se second
#define elif else if
#define show(x) cout<<#x<<" is "<<x<<"\n";
#define show2(x,y) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<"\n";
#define show3(x,y,z) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<"\n";
#define showarr(x) cout<<#x<<": ";for(auto &i:x)cout<<i<<" ";cout<<"\n";
typedef long long ll;
typedef unsigned long long ull;

inline ll read(){
    ll x=0,f=1;char ch=getchar();
    while(!isdigit(ch))f=(ch=='-')?-1:1,ch=getchar();
    while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    return x*f;
}

vector<ll> normalise(vector<ll> orivect) {
    vector<pair<ll, ll>> pairedvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        pairedvect[i] = mp(orivect[i], i);
    }
    sort(pairedvect.begin(), pairedvect.end());
    ll cnt = 0, las = pairedvect[0].fi;
    vector<ll> ansvect(orivect.size());
    for (ll i = 0; i < pairedvect.size(); i++) {
        if (las < pairedvect[i].fi) {
            las = pairedvect[i].fi;
            cnt++;
        }
        ansvect[pairedvect[i].se] = cnt;
    }
    return ansvect;
}

ll n, k;
vector<pair<pii, ll>> c, d;
vector<pii> arr;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> k;
    c.resize(n);
    for (ll i = 0; i < n; i++) {
        cin >> c[i].fi.se;
        c[i].se = i;
    }
    for (ll i = 0; i < n; i++) {
        cin >> c[i].fi.fi; // diff
    }
    sort(c.begin(), c.end());
    ll las = -1;
    for (ll i = 0; i < n; i++) {
        if (las == c[i].fi.fi) continue;
        las = c[i].fi.fi;
        d.pb(c[i]);
    }
    ll dlen = d.size();
    if (dlen < k) {
        cout << "-1\n";
        return 0;
    }
    // for (ll i = 0; i < d.size(); i++) {
    //     cout << d[i].fi.fi << ' ' << d[i].fi.se << ' ' << d[i].se << " OK!\n";
    // }
    for (ll i = 0; i < dlen; i++) {
        swap(d[i].fi.fi, d[i].fi.se); // result: cancer diff no
    }
    arr.resize(k);
    sort(d.begin(), d.end());
    ll ans = 0;
    for (ll i = 0; i < k; i++) {
        ans += d[i].fi.fi;
        arr[i] = mp(d[i].fi.se, d[i].se);
    }
    sort(arr.begin(), arr.end());
    cout << ans << "\n";
    for (ll i = 0; i < k; i++) {
        cout << arr[i].se+1;
        if (i == k-1) {
            cout << "\n";
        } else {
            cout << ' ';
        }
    }
}

/*
- Use getline(cin, [string var]); to grab the ENTIRE string because it is safer
- "typedef" to shorten data types, ex long long -> ll
- #define to change commands
- __LINE__ shows the line of code it's currently running
- #v shows the name of the variable itself
- vector<data_type> variable_name(n, x) creates a vector of size n, all containing value x
- stable_partition(l, r, f) means that from iterator l to r, a function f will be executed. {a<ll>, b<ll>}.
* If f's value if true, the value of iterator relocated to a. else go to b. replaces the value of iterator from l to r.
- LLONG_MAX is max of long long
RUNNING INTERACTIVE PROBLEMS:
- In terminal: "cd [folder_name]" to transverse
- g++ [headerfiles] [funct files] [grader file]
- ./[exec file created]
*/
