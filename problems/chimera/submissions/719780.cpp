#include <bits/stdc++.h>
#include "chimera.h"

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
//ll mod = 1e9+7;
ll inf = 1e18;
const ll maxn = 1e5+5;
ll mod = 998244353;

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
};

vector<int> last_pos(1005, 0);
int pos[40005]; // pos is index of where the last occurence is
wavelet_tree* wt = nullptr;

void initialise(int N, int Q, std::vector<int> A){
	int n = N;
		
	vector<int> v(n + 1);
	rep(i, 1, n + 1) {
		v[i] = A[i - 1];
	}
	
	rep(i, 1, n + 1){
		pos[i] = last_pos[v[i]];
		last_pos[v[i]] = i;
	}
	
	int mx = *max_element(pos + 1, pos + n + 1);
	wt = new wavelet_tree(pos + 1, pos + n + 1, 0, mx);
}


int query(int l, int r) {
	l++; r++;
	return wt->kOrLess(l, r, l - 1);
}