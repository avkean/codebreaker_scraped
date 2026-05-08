// Mixed stage 2/3, split stage2a/2b, score > 70

#include "toxic.h"

#include <bits/stdc++.h>
using namespace std;

#define DEBUG(x) // cout << "[DEBUG]"#x"=" << x << endl

template<typename T>
ostream &operator<<(ostream &os, const vector<T> &v) {
	os << "{";
	for (auto x: v) {
		os << x << ", ";
	}
	os << "}";
	return os;
}

// first round: 300 / 8 = 37.5

// T, R, S

// a) If no T, we still don't know R+S mix
//   R+S => n
//    => add a T, we found all S     // need a T

// b) if has T, we know all S, remaing is T+R mix
//   T+R+S => S     (< n)
//    => how to deal with T+R mix of 8, such as TRTRTRTR  
//    => remember that T <= 30. so if #group > 30, you will find some no T group
//    => half-split large group has best information input, to find no T group

struct Solver {
	int n = 0;
	int countT = 0;
	int lastT = -1;
	string ans = "";
	vector<int> name = {};

	vector<tuple<int, int, vector<int>>> RS_vec = {};
	priority_queue<tuple<int, vector<int>>> TR_group = {};

	Solver(int n) {
		this->n = n;
		ans = string(n+1, 'R');
		name = vector<int>(n+1);

		iota(begin(name), end(name), 0);

		// https://en.cppreference.com/w/cpp/algorithm/random_shuffle
		std::random_device rd;
		std::mt19937 rg(rd());
//		shuffle(begin(name)+1, end(name), rg);
	}


	void recordTR(const vector<int> &v2) {
		if (v2.size()==1) {
			lastT = v2[0];
			ans[lastT] = 'T';
			countT += 1;
		} else {
			TR_group.push({v2.size(), v2});
		}
		DEBUG(countT);
	}

	void determineSR(int x0, int x1, int q) {
		int b = 1;
		for (int x = x0; x <= x1; ++x) {
			if (b & q) {     // b in q as binary_set
				ans[name[x]] = 'S';
			} else {
				ans[name[x]] = 'R';
			}
			b <<= 1;
		}
	}

	// return true if noT
	bool processTR(const vector<int> &v2) {
		auto v = vector<int>();
		if (RS_vec.size()) {
			v = get<2>(RS_vec.back()); // don't pop_back yet, need it later
		}
		v.insert(end(v), begin(v2), end(v2));
		int q = query_sample(v);
		DEBUG(q);
		if (q == size(v)) {   // no T, v2 is all R, but RS_vec still no info
			for (auto x: v2) {
				ans[x] = 'R';
			}
		} else {     // still TR mix, v2 no info, need to further halfsplit, but RS_vec has info
			recordTR(v2);
			if (RS_vec.size()) {
				auto [x0, x1, v] = RS_vec.back();
				RS_vec.pop_back();
				determineSR(x0, x1, q);
			}
		}
		return q == size(v);
	}


	void solve() {

		DEBUG("stage 1");
		for (int i = 1; i <= n; i += 8) {
			auto v= vector<int>();
			v.reserve(300);
			int k = min(7, n-i);
			for (int j = 0; j <= k; ++j) {
				int x = i + j;
				auto v2 = vector<int>(1 << j, name[x]);
				v.insert(end(v), begin(v2), end(v2));
			}
			DEBUG(v.size());
			DEBUG(v);
			int q = query_sample(v);
			DEBUG(q);
			if (q == v.size()) {   // nobody die, no T
				RS_vec.push_back({i, i+k, move(v)});
			} else {    // found S, remaining are T+R mix
				auto v2 = vector<int>();
				for (int j = 0; j <= k; ++j) {
					int x = i + j;
					if ((1<<j) & q) {     // b in q as binary_set
						ans[name[x]] = 'S';
					} else {
						v2.push_back(name[x]);
					}
				}
				recordTR(v2);
			}
			DEBUG(ans);
		}

		while (countT < 30 && TR_group.size()) {
			DEBUG("stage 2a");
			auto TR_maybe_vec = vector<int>();
			while (countT < 30 && TR_group.size()) {
				auto [ignore, v] = TR_group.top();
				TR_group.pop();
				DEBUG(v);
				assert(v.size() > 1);
				int mid = v.size() / 2;
				bool noT = processTR(vector(begin(v), begin(v)+mid));
				if (noT) { // right must have T, no need to test it, going to halfsplit
					recordTR(vector(begin(v)+mid, end(v)));
				} else { // left has T, right might have no T, worth testing
					TR_maybe_vec.insert(end(TR_maybe_vec), begin(v)+mid, end(v));
				}
				DEBUG(ans);
			}
			DEBUG(TR_maybe_vec.size());
			DEBUG(30 - countT);
			//  ((m / k - p) * k) / (m/k)
			// = (m - p*k)*k / m
			// =  k - p/m * k^2
			// => k = m/2p
			if (countT < 30 && TR_maybe_vec.size()) {
				DEBUG("stage 2b");
				int k = TR_maybe_vec.size() / (2 * (30 - countT));
				if (k == 0) {
					k = 1;
				}
				for (int i = 0; i < TR_maybe_vec.size(); i += k) {
					int k2 = min(k, int{TR_maybe_vec.size() - i});
					auto v2 = vector(begin(TR_maybe_vec)+i, begin(TR_maybe_vec)+i+k2);
					int q = query_sample(v2);
					DEBUG(q);
					if (q == v2.size()) {
						for (auto x: v2) {
							ans[x] = 'R';
						}
					} else {
						assert(q == 0);
						recordTR(v2);
					}
				}
			}
		}
		// all the TR_group/TR_maybe_vec will be 'R', prefilled

		assert(lastT != -1);

		DEBUG("stage 3");
		for (auto [x0, x1, v]: RS_vec) {
			v.push_back(lastT);
			DEBUG(v);
			int q = query_sample(v);
			DEBUG(q);
			DEBUG(ans);
			determineSR(x0, x1, q);
		}

		// output
		for (int x = 1; x <= n; ++x) {
			answer_type(x, ans[x]);
		}
	}

};


void determine_type(int n){
	auto solver = Solver(n);
	solver.solve();
}