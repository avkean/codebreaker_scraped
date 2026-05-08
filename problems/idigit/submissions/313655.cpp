/*************************************
*    author: marvinthang             *
*    created: 30.07.2023 09:12:45    *
*************************************/

#include <bits/stdc++.h>

using namespace std;

#define                  fi  first
#define                  se  second
#define                left  ___left
#define               right  ___right
#define                TIME  (1.0 * clock() / CLOCKS_PER_SEC)
#define             MASK(i)  (1LL << (i))
#define           BIT(x, i)  ((x) >> (i) & 1)
#define  __builtin_popcount  __builtin_popcountll
#define              ALL(v)  (v).begin(), (v).end()
#define           REP(i, n)  for (int i = 0, _n = (n); i < _n; ++i)
#define          REPD(i, n)  for (int i = (n); i-- > 0; )
#define        FOR(i, a, b)  for (int i = (a), _b = (b); i < _b; ++i) 
#define       FORD(i, b, a)  for (int i = (b), _a = (a); --i >= _a; ) 
#define       FORE(i, a, b)  for (int i = (a), _b = (b); i <= _b; ++i) 
#define      FORDE(i, b, a)  for (int i = (b), _a = (a); i >= _a; --i) 
#define        scan_op(...)  istream & operator >> (istream &in, __VA_ARGS__ &u)
#define       print_op(...)  ostream & operator << (ostream &out, const __VA_ARGS__ &u)
#ifdef LOCAL
    #include "debug.h"
#else
    #define file(name) if (fopen(name".inp", "r")) { freopen(name".inp", "r", stdin); freopen(name".out", "w", stdout); }
    #define DB(...) 23
    #define db(...) 23
    #define debug(...) 23
#endif

template <class U, class V> scan_op(pair <U, V>)  { return in >> u.first >> u.second; }
template <class T> scan_op(vector <T>)  { for (size_t i = 0; i < u.size(); ++i) in >> u[i]; return in; }
template <class U, class V> print_op(pair <U, V>)  { return out << '(' << u.first << ", " << u.second << ')'; }
template <size_t i, class T> ostream & print_tuple_utils(ostream &out, const T &tup) { if constexpr(i == tuple_size<T>::value) return out << ")";  else return print_tuple_utils<i + 1, T>(out << (i ? ", " : "(") << get<i>(tup), tup); }
template <class ...U> print_op(tuple<U...>) { return print_tuple_utils<0, tuple<U...>>(out, u); }
template <class Con, class = decltype(begin(declval<Con>()))> typename enable_if <!is_same<Con, string>::value, ostream&>::type operator << (ostream &out, const Con &con) { out << '{'; for (__typeof(con.begin()) it = con.begin(); it != con.end(); ++it) out << (it == con.begin() ? "" : ", ") << *it; return out << '}'; }

// end of template

int N, S;
long long K;
vector <int> D;

void init(void) {
	cin >> N >> K >> S;
	D.resize(S); cin >> D;
}

string solve(int n, long long k, vector <int> d) {
	if (!n) return "";
	int odd = -1, even = -1;
	for (int x: d) if (x & 1) odd = x; else even = x;
	long long full = MASK(n) - 1;
	if (~odd && ~even) {
		string res;
		long long cur = 0;
		unsigned long long mask_odd = odd & full;
		unsigned long long mask_even = even & full;
		REP(i, n) {
			if (BIT(cur, i) != BIT(k, i)) {
				cur = (cur + mask_odd) & full;
				res += char('0' + odd);
			} else {
				cur = (cur + mask_even) & full;
				res += char('0' + even);
			}
			mask_even = (mask_even * 10) & full;
			mask_odd = (mask_odd * 10) & full;
		}
		reverse(ALL(res));
		return res;
	}
	if (~odd) {
		for (int &x: d) --x;
		unsigned long long mask = 1;
		REP(i, n) {
			k = (k - mask + full + 1) & full;
			mask = (mask * 10) & full;
		}

	}
	if (k & 1) return "-1";
	for (int &x: d) x >>= 1;
	string res = solve(n - 1, k >> 1, d);
	if (res == "-1") return res;
	res.insert(res.begin(), char('0' + d[0]));
	for (char &c: res) c += c - '0' + (odd != -1);
	return res;
}

void process(void) {
	cout << solve(N, K, D) << '\n';
}

int main(void) {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); // cout.tie(nullptr);
	file("idigit");
	int t; cin >> t;
	while (t--) {
		init();
		process();
	}
	cerr << "Time elapsed: " << TIME << " s.\n";
	return (0^0);
}