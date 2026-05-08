#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef vector<int> veci;
typedef vector<ll> vecll;
#define fi first
#define se second
#define vec vector
#define pq priority_queue
int main() {
	ios_base::sync_with_stdio(false); cin.tie(0);
	int tc;
    cin >> tc;
    while (tc--) {
        int n, k;
        cin >> n >> k;
        string s="";
        while (n>0) {
            s = char('a' + (n%k==0 ? k : n%k) - 1) + s;
            n -= (n%k==0 ? k: n%k);
            n /= k;
        }
        cout << s << '\n';
    }
	return 0;
}