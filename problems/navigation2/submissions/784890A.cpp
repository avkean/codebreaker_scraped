#include "Anna.h"
#include <vector>
using namespace std;

namespace {

} // namespace

void Anna(int N, int K, std::vector<int> R, std::vector<int> C) {
	vector<int> exist(9, 0);
	for (int i = 0; i < 7; i++) exist[(R[i] % 3) * 3 + (C[i] % 3)] = 1;
	int spec = 0;
	for (int i = 0; i < 9; i++) {
		if (exist[i] == 0) {
			spec = i;
			break;
		}
	}
	spec = ((spec / 3 + 1) % 3) * 3 + (spec % 3 + 1) % 3;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			int ci = (i % 3 + 3 - spec / 3) % 3, cj = (j % 3 + 3 - spec % 3) % 3;
			int k = ci * 3 + cj;
			if (k == 8) {
				SetFlag(i, j, 12);
				continue;
			}
			if (k == 7) {
				bool did = 0;
				for (int l = 0; l < 7; l++) {
					if (i == R[l] && j == C[l]) {
						SetFlag(i, j, l + 1);
						did = 1;
						break;
					}
				}
				if (!did) SetFlag(i, j, 12);
				continue;
			}
			if (i - 1 <= R[k] && R[k] <= i + 1 && j - 1 <= C[k] && C[k] <= j + 1) {
				int v = (R[k] - i + 1) * 3 + (C[k] - j + 1);
				int c1 = ((3 + spec / 3 - i % 3) % 3) * 3 + (3 + spec % 3 - j % 3) % 3;
				if (v == 4) v = ((3 + spec / 3 - i % 3) % 3) * 3 + (5 + spec % 3 - j % 3) % 3;
				v -= v > max(c1, 4);
				v -= v > min(c1, 4);
				SetFlag(i, j, 5 + v);
				continue;
			}
			R[k] += 1 - i % 3, C[k] += 1 - j % 3;
			int fi = R[k] - R[k] % 3 + i % 3, fj = C[k] - C[k] % 3 + j % 3;
			R[k] -= 1 - i % 3, C[k] -= 1 - j % 3;
			if (j < fj) SetFlag(i, j, 1);
			else if (j > fj) SetFlag(i, j, 2);
			else if (i < fi) SetFlag(i, j, 3);
			else SetFlag(i, j, 4);
		}
	}
}
