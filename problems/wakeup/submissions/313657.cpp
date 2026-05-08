/*************************************
*    author: marvinthang             *
*    created: 30.07.2023 14:12:16    *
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
template <class A, class B> bool minimize(A &a, B b)  { if (a > b) { a = b; return true; } return false; }
template <class A, class B> bool maximize(A &a, B b)  { if (a < b) { a = b; return true; } return false; }

// index from 0
template <class T = int>
    struct Fenwick {

        T *bit = nullptr;
        int n;

        Fenwick(int _n = 0) {
            resize(_n);
        }

        void reset(void) {
            fill(bit, bit + 1 + n, T(0));
        }

        void resize(int _n) {
            if (bit != nullptr) delete[] bit;
            n = _n;
            bit = new T[n + 1];
            reset();
        }

        void update(int i, T val) {
            assert(0 <= i);
            ++i;
            for (; i <= n; i += i & -i) bit[i] += val;
        }

        T get(int i) {
            if (i < 0) return T(0);
            ++i;
            i = min(i, n);
            T res(0);
            for (; i > 0; i -= i & -i)
                res += bit[i];
            return res;
        }

        int upper_bound(T val) {
            int res = 0;
            for (int i = __lg(n); i >= 0; --i) {
                if ((res | MASK(i)) <= n && val >= bit[res | MASK(i)]) {
                    res |= MASK(i);
                    val -= bit[res];
                }
            }
            return res;
        }

        int lower_bound(T val) {
            int res = 0;
            for (int i = __lg(n); i >= 0; --i) {
                if ((res | MASK(i)) <= n && val > bit[res | MASK(i)]) {
                    res |= MASK(i);
                    val -= bit[res];
                }
            }
            return res;
        }

    };


// end of template

const int MAX_N = 1e5 + 5;
const int MAX_K = 5;
const int INF = 1e9;

int N, K, T[MAX_K][MAX_N];

void init(void) {
	cin >> N >> K;
	REP(i, K) REP(j, N) cin >> T[i][j];
}

void process(void) {
	cout << setprecision(2) << fixed;
	if (K == 2) {
		double l = 0, r = INF;
		vector <pair <int, int>> val;
		REP(i, N) val.emplace_back(T[0][i], T[1][i]);
		sort(ALL(val), [&] (pair <int, int> a, pair <int, int> b) {
			return a.fi * b.se < b.fi * a.se;
		});
		auto check = [&] (double tt) {
			double sum_a = 0, sum_b = 0;
			for (auto [a, b]: val) {
				double add_a = min((double) a, tt - sum_a);
				sum_a += add_a;
				sum_b += (1 - add_a / a) * b;
			}
			return max(sum_a, sum_b) <= tt;
		};
		REP(love, 40) {
			double m = (l + r) / 2;
			if (check(m)) r = m;
			else l = m;
		}
		cout << l << '\n';
		return;
	}
	REP(i, K) REP(j, N) T[i][j + N] = T[i][j];
	N += N;

	vector <int> order[3][3], pos[3][3];
	REP(i, K) REP(j, K) if (i != j) {
		order[i][j].resize(N);
		iota(ALL(order[i][j]), 0);
		sort(ALL(order[i][j]), [&] (int a, int b) { return T[i][a] * T[j][b] < T[i][b] * T[j][a]; });
		pos[i][j].resize(N);
		REP(k, N) pos[i][j][order[i][j][k]] = k;
	}
	auto check = [&] (double tt) {
		REP(c, K) {
			int a = -1, b = -1;
			REP(x, K) if (x != c) {
				if (a == -1) a = x;
				else b = x;
			}
			Fenwick <int> sum_a_pref(N), sum_c_pref(N), sum_b_suff(N), sum_c_suff(N);
			int sum_allc_pref = 0, sum_allc_suff = 0;
			REP(i, N) {
				sum_b_suff.update(pos[b][c][i], T[b][i]);
				sum_c_suff.update(pos[b][c][i], T[c][i]);
				sum_allc_suff += T[c][i];
			}
			REP(ppp, N + 1) {
				double cur_c = 0;
				int p = sum_a_pref.lower_bound(ceil(tt));
				if (p < N) {
					int sum = sum_a_pref.get(p - 1);
					cur_c += (1 - (tt - sum) / T[a][order[a][c][p]]) * T[c][order[a][c][p]];
					cur_c += sum_allc_pref - sum_c_pref.get(p);
				}
				p = sum_b_suff.lower_bound(ceil(tt));
				if (p < N) {
					int sum = sum_b_suff.get(p - 1);
					cur_c += (1 - (tt - sum) / T[b][order[b][c][p]]) * T[c][order[b][c][p]];
					cur_c += sum_allc_suff - sum_c_suff.get(p);
				}
				if (cur_c <= tt) return true;
				if (ppp == N) break;
				int i = order[a][b][ppp];
				sum_a_pref.update(pos[a][c][i], T[a][i]);
				sum_c_pref.update(pos[a][c][i], T[c][i]);
				sum_allc_pref += T[c][i];

				sum_b_suff.update(pos[b][c][i], -T[b][i]);
				sum_c_suff.update(pos[b][c][i], -T[c][i]);
				sum_allc_suff -= T[c][i];
			}
		}
		return false;
	};

	double l = 0, r = INF;
	REP(love, 40) {
		double m = (l + r) / 2;
		if (check(m)) r = m;
		else l = m;
	}
	cout << l / 2 << '\n';
}

int main(void) {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); // cout.tie(nullptr);
	file("wakeup");
	init();
	process();
	cerr << "Time elapsed: " << TIME << " s.\n";
	return (0^0);
}