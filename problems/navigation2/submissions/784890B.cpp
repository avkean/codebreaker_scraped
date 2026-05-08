#include "Bruno.h"
#include <vector>
#include <bits/stdc++.h>
using namespace std;

namespace {

} // namespace

std::vector<int> Bruno(int K, std::vector<int> value) {
	vector<int> answer(7, 0);
	int spec = 0;
	for (int i = 0; i < 3; i++) {
		if (max(max(value[i * 3], value[i * 3 + 1]), value[i * 3 + 2]) == 12) {
			if (value[i * 3] != 12 && value[i * 3 + 2] == 12) spec = i * 3;
			else if (value[i * 3 + 1] != 12 && value[i * 3] == 12) spec = i * 3 + 1;
			else spec = i * 3 + 2;
		}
	}
	for (int i = 0; i < 7; i++) {
		int ci = i / 3, cj = i % 3;
		ci += spec / 3 + 1, cj += spec % 3;
		ci %= 3, cj %= 3;
		int v = value[ci * 3 + cj];
		if (v <= 4) {
			answer[i] = v - 1;
			continue;
		}
		ci--, cj--, v -= 5;
		int c1 = ((3 + spec / 3 - ci) % 3) * 3 + (5 + spec % 3 - cj) % 3;
		v += v >= min(c1, 4);
		v += v >= max(c1, 4);
		if (v == ((3 + spec / 3 - ci) % 3) * 3 + (4 + spec % 3 - cj) % 3) {
			if (ci + v / 3 >= 0 && ci + v / 3 <= 2 && cj + v % 3 >= 0 && cj + v % 3 <= 2) {
				if (value[(ci + v / 3) * 3 + cj + v % 3] != i + 1) v = 4;
			}
			else if (abs(ci) + abs(cj) == 1) v = 4;
		}
		ci += v / 3 - 1, cj += v % 3 - 1;
		if (cj > 0) answer[i] = 0;
		else if (cj < 0) answer[i] = 1;
		else if (ci > 0) answer[i] = 2;
		else if (ci < 0) answer[i] = 3;
		else answer[i] = 4;
	}
	return answer;
}
