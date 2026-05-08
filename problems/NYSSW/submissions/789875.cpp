#include <bits/stdc++.h>
using namespace std;

void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

struct wavelet_tree{
    int low, high;
    wavelet_tree *l, *r;
    vector<int> freq;
    wavelet_tree(int* from, int* to, int x, int y)
    {
        low = x, high = y;
        if (from >= to)
            return;
        if (high == low) {
            freq.reserve(to - from + 1);
            freq.push_back(0);
            for (auto it = from; it != to; it++)
                freq.push_back(freq.back() + 1);
            return;
        }
        int mid = (low + high) / 2;
        auto lessThanMid = [mid](int x) {
            return x <= mid;
        };
        freq.reserve(to - from + 1);
        freq.push_back(0);
        for (auto it = from; it != to; it++)
            freq.push_back(freq.back() + lessThanMid(*it));       
        auto pivot = stable_partition(from, to, lessThanMid);
        l = new wavelet_tree(from, pivot, low, mid);
        r = new wavelet_tree(pivot, to, mid + 1, high);
    }
 	//no. of elements in [l, r] less than or equal to k
    int kOrLess(int l, int r, int k)
    {
        if (l > r or k < low)
            return 0;
        if (high <= k)
            return r - l + 1;
        int LtCount = freq[l - 1];
        int RtCount = freq[r];
        return (this->l->kOrLess(LtCount + 1, RtCount, k) +
             this->r->kOrLess(l - LtCount, r - RtCount, k));
    }
    int kOrMore(int l, int r, int k){
    	return r - l + 1 - kOrLess(l, r, k - 1);
	}

    //kth smallest in [l, r]
    int kth(int l, int r, int k) {
        if (l > r) return 0;
        if (low == high) return low;
        //how many numbers in left node from [l, r]
        int inleft = freq[r] - freq[l - 1];
        int lb = freq[l - 1];
        int rb = freq[r];

        if (k <= inleft) return this->l->kth(lb + 1, rb, k);
        return this->r->kth(l - lb, r - rb, k-inleft);
    }
};


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

    int n; cin >> n;
    int wt[n + 1];

    rep(i, 1, n + 1) cin >> wt[i];

    wavelet_tree T(wt + 1, wt + n + 1, 1, n);

    // how many between l and r, is between l and r
    auto query = [&](int l, int r) {
        return T.kOrLess(l, r, r) - T.kOrLess(l, r, l - 1);
    };

    int q;
    cin >> q;

    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;

        if (query(l, r) < x) {
            cout << -1 << nl;
            continue;
        }

        int lo = l - 1, hi = r;
        while (hi - lo > 1) {
            int m = (hi + lo) / 2;

            if (T.kOrLess(l, m, r) - T.kOrLess(l, m, l - 1) >= x) {
                hi = m;
            } else {
                lo = m;
            }
        }
        cout << hi << nl;
    }
}

/*

*/