#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
//~ #define int long long
#define mp make_pair
#define mt make_tuple
#define pb push_back
#define ppb pop_back
#define eb emplace_back
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
using db = double;
using ll = long long;
using ld = long double;
using ii = pair<int, int>;
using iii = tuple<int, int, int>;
using iiii = tuple<int, int, int, int>;
template<class key, class value = null_type, class cmp = less<key> >
using ordered_set = tree<key, value, cmp, rb_tree_tag, tree_order_statistics_node_update>;

int N, A[100005], B[100005], C[100005];

#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt,tune=native")

void read(int &v) {
    v = 0;
    char ch = getchar_unlocked();
    for (; ch < '0' || ch > '9'; ch = getchar_unlocked());
    for (; '0' <= ch && ch <= '9'; ch = getchar_unlocked())
        v = (v << 3) + (v << 1) + (ch & 15);
}

main() {
	read(N);
	for (int i = 0; i < N; i++) {
		read(A[i]);
	}
	for (int i = 0; i < N; i++) {
		read(B[i]);
	}
	for (int i = 0; i < N; i++) {
		int B_i = B[i], A_i = A[i];
		for (int j = 0; i + j < N; j++) {
			C[j]+=A_i&((((B[i + j] - B_i)))>>31);
		}
		for (int j = N - i; j < N; j++) {
			C[j]+=A_i&((((B[i + j - N] - B_i)))>>31);
		}
	}
	for (int i = 0; i < N; i++) {
		printf("%d ", C[i]);
	}
}
