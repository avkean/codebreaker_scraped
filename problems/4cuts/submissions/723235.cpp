#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define vi vector<ll>
#define vii vector<pair<int,int>>
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll inf = 1e18;
const ll maxn = 1e5+5;
ll mod = 1e9 + 7;


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int N;
    cin >> N;
    vector<ll> A(N), prefix(N + 1, 0);

    // Compute prefix sums
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        prefix[i + 1] = prefix[i] + A[i];
    }

    ll ans = LLONG_MAX;

    // Iterate over possible positions of the middle cut
    for (int i = 1; i < N - 2; ++i) {
        // -------- Left half: A[0..i] --------
        ll totalL = prefix[i + 1];
        int l = 0, r = i;

        // Binary search to split left half into B and C
        while (l < r) {
            int m = (l + r) / 2;
            ll sumB = prefix[m + 1];
            ll sumC = totalL - sumB;
            if (sumB < sumC) l = m + 1;
            else r = m;
        }

        // Try both l and l+1 to ensure best partition
        ll P1 = prefix[l],     Q1 = totalL - P1;
        ll P2 = prefix[l + 1], Q2 = totalL - P2;

        vector<pair<ll, ll>> leftOptions = {{P1, Q1}, {P2, Q2}};

        // -------- Right half: A[i+1..N-1] --------
        ll totalR = prefix[N] - prefix[i + 1];
        l = i + 1, r = N - 1;

        // Binary search to split right half into D and E
        while (l < r) {
            int m = (l + r) / 2;
            ll sumD = prefix[m + 1] - prefix[i + 1];
            ll sumE = totalR - sumD;
            if (sumD < sumE) l = m + 1;
            else r = m;
        }

        // Try both l and l+1 for best split
        ll R1 = prefix[l]     - prefix[i + 1], S1 = totalR - R1;
        ll R2 = prefix[l + 1] - prefix[i + 1], S2 = totalR - R2;

        vector<pair<ll, ll>> rightOptions = {{R1, S1}, {R2, S2}};

        // Try all combinations of left and right splits
        for (auto [P, Q] : leftOptions) {
            for (auto [R, S] : rightOptions) {
                ll mx = max({P, Q, R, S});
                ll mn = min({P, Q, R, S});
                ans = min(ans, mx - mn);
            }
        }
    }

    cout << ans << '\n';
    return 0;
	
	
}



/*

*/

