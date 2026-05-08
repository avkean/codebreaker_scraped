
#include <bits/stdc++.h>

#include "guessarray.h"
using namespace std;

void doProblem(int n, int k, int q, int* ans) {
    vector<int> done(n);
    for (int i = 0; i < n - 1; i++) {
        int repeat = q / (n - i - 1);
        int need_repeat = max(n > 300 ? 3 : 4, repeat / (n - i - 1));
        vector<int> cnt(n);
        int _max = 0;
        while (_max < need_repeat && q--) {
            int x = query(i, i);
            if (done[x]) continue;
            cnt[x]++;
            _max = max(_max, cnt[x]);
        }
        ans[i] = max_element(cnt.begin(), cnt.end()) - cnt.begin();
        done[ans[i]] = 1;
    }
    ans[n - 1] = n * (n - 1) / 2 - accumulate(ans, ans + n - 1, 0);
}

