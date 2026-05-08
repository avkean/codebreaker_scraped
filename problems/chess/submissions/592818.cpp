#include <bits/stdc++.h>
using namespace std;

#define ii pair<int, int>
#define iii pair<ii, int>
#define l2 long long

l2 ans = 0;

map<int, int> rp; //keep track of power xor
map<int, int> cp;
map<int, l2> rc; //count number of row with power x
map<int, l2> cc;

void update(int R, int C, int X) {
	ans += cc[rp[R]];
	rc[rp[R]]--;
	ans += rc[cp[C]];
	cc[cp[C]]--;
	rp[R] = rp[R]^X;
	cp[C] = cp[C]^X;
	rc[rp[R]]++;
	ans -= cc[rp[R]];
	cc[cp[C]]++;
	ans -= rc[cp[C]];}

int main() {
	int N, K, P;
	cin >> N >> K >> P;
	set<iii> s;
	rc[0] = N;
	cc[0] = N;
	for (int i = 0; i < K; i++) {
		int R, C, X;
		cin >> R >> C >> X;
		s.insert({{R, C}, X});
		update(R, C, X);}
	set<iii>::iterator it;
	for (int i = 0; i < P; i++) {
		int r1, c1, r2, c2;
		cin >> r1 >> c1 >> r2 >> c2;
		it = s.lower_bound({{r1, c1}, 0});
		int X = (*it).second;
		s.insert({{r2, c2}, X});
		s.erase(it);
		update(r1, c1, X);
		update(r2, c2, X);
		cout << ans << "\n";}
	return 0;}