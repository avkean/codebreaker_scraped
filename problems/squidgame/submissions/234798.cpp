#include <bits/stdc++.h>
#define fast_input ios_base::sync_with_stdio(0); cin.tie(0);
 
using namespace std;
#define int long long
using ii=pair<int, int>;
using iii=pair<ii, int>;
using iiii=pair<ii, ii>;
using ll=long long;
using ull=unsigned long long;
#define pq priority_queue
#define FOR(v, s, e) for (int v = s; v < e; ++v)
#define FOR_REV(v, s, e) for (int v = e - 1; v >= s; --v)
#define fi first
#define se second
 
#define INF 9000000000000000000LL
 
int n, ans, max_tmp_idx = 0, min_tmp_idx = 0, l_min_temp, min_tmp, max_tmp, pos;
int p1, p2;
int to_subtr, target_tmp, new_tmp;
multiset<int> s1;
set<ii> s2, s3;
int tmps[200005];
int curr_tmp[200005];
int pfx[200005];
int sfx[200005];
int min_tmps[200005];
 
int32_t main() {
    fast_input;
    cin >> n;
    FOR(i, 1, n + 1) {
        cin >> tmps[i];
        curr_tmp[i] = curr_tmp[i - 1] + tmps[i];
        if (curr_tmp[i] > curr_tmp[max_tmp_idx]) {
            max_tmp_idx = i;
        }
        else if (curr_tmp[i] < curr_tmp[min_tmp_idx]) {
            min_tmp_idx = i;
        }
    }
 
    // ensure |max_tmp| > |min_tmp|
    if (-curr_tmp[min_tmp_idx] > curr_tmp[max_tmp_idx]) {
        FOR(i, 1, n + 1) {
            curr_tmp[i] = -curr_tmp[i];
            tmps[i] = -tmps[i];
        }
 
        max_tmp_idx = min_tmp_idx;
    }
 
    // find "splitting points", so we can do the ranges in correct order
    l_min_temp = curr_tmp[max_tmp_idx];
    min_tmps[max_tmp_idx] = curr_tmp[max_tmp_idx];
    min_tmps[max_tmp_idx+1] = curr_tmp[max_tmp_idx];
 
    FOR_REV(i, 1, max_tmp_idx) {
        min_tmps[i] = min(min_tmps[i+1], curr_tmp[i]);
    }
 
    FOR(i, max_tmp_idx + 1, n) {
        min_tmps[i+1] = min(min_tmps[i], curr_tmp[i]);
    }
 
    // compute prefix/suffix temps for outside range
    FOR(i, 1, n) {
        pfx[i] = max(pfx[i - 1], abs(curr_tmp[i]));
    }
 
    sfx[n] = abs(curr_tmp[n]);
 
    FOR_REV(i, 1, n) {
        sfx[i] = max(sfx[i + 1], abs(curr_tmp[i]));
    }
 
    max_tmp = curr_tmp[max_tmp_idx];
    ans = max_tmp;
 
    // forward pass
    p1 = n;
    p2 = n;
    FOR(i, 1, max_tmp_idx + 1) {
        if (ans <= pfx[i - 1]) break;
 
        // move outer set (s1) out, assume min_tmps[p1] >= min_tmps[i]
        // f(i) = max_tmp - tmps[i]
        // k(i) = min_tmps[i] - tmps[i]
        // g(p1) = tmps[p1]
        // cost = (f(i) - k(i) + abs(f(i) + k(i) + 2g(p1)))) / 2
 
        while (sfx[p1] <= pfx[i - 1] && p1 > max_tmp_idx) {
            s1.insert(2 * tmps[p1]);
            --p1;
        }
 
        // f(p2) = max_tmp + tmps[p2]
        // k(p2) = min_tmps[p2] + tmps[p2]
        // g(i) = -tmps[i]
 
        while (p2 > p1 && min_tmps[p2] < min_tmps[i]) {
            s1.erase(s1.find(2 * tmps[p2]));
 
            int cost = max_tmp + tmps[p2];
            int thres = - 2 * tmps[p2] - (max_tmp + min_tmps[p2]);
            auto it = s2.lower_bound(ii{thres, INF});
            if (it == s2.begin() || (*prev(it)).se > cost) {
                it = s2.insert(ii{thres, cost}).fi;
                auto it_n = next(it);
                while (it_n != s2.end() && (*it_n).se >= cost) {
                    s2.erase(it_n);
                    it_n = next(it);
                }
            }
            cost = - min_tmps[p2] - tmps[p2];
            it = s3.lower_bound(ii{thres, -INF});
            if (it == s3.end() || (*it).se > cost) {
                it = s3.insert(ii{thres, cost}).fi;
                if (it != s3.begin()) {
                    auto it_n = prev(it);
                    while ((*it_n).se >= cost) {
                        s3.erase(it_n);
                        if (it == s3.begin()) break;
                        it_n = prev(it);
                    }
                }
            }
            --p2;
        }
 
        // int n_ans = INF;
        // get answer for p1
        auto it = s1.lower_bound(2 * tmps[i] - (max_tmp + min_tmps[i]));
        if (it != s1.end()) {
            ans = min(ans, max(pfx[i - 1], (max_tmp - min_tmps[i] + abs(*it - 2 * tmps[i] + (max_tmp + min_tmps[i]))) / 2));
        }
        if (it != s1.begin()) {
            ans = min(ans, max(pfx[i - 1], (max_tmp - min_tmps[i] + abs(*prev(it) - 2 * tmps[i] + (max_tmp + min_tmps[i]))) / 2));
        }
 
        // get answer for p2
        auto it1 = s2.lower_bound(ii{-2 * tmps[i], INF});
        int cost = INF;
        if (it1 != s2.begin()) cost = (*prev(it1)).se;
 
        ans = min(ans, max(pfx[i - 1], cost - tmps[i]));
 
        it1 = s3.lower_bound(ii{-2 * tmps[i], -INF});
        cost = INF;
        if (it1 != s3.end()) cost = (*it1).se;
 
        ans = min(ans, max(pfx[i - 1], cost + tmps[i]));
    }
 
    s1.clear();
    s2.clear();
    s3.clear();
 
    // reverse pass
    p1 = 1;
    p2 = 1;
    FOR_REV(j, max_tmp_idx + 1, n + 1) {
        if (ans <= sfx[j]) break;
 
        // move outer set (s1) out, assume min_tmps[p1] >= min_tmps[j]
        // f(j) = max_tmp + tmps[j]
        // k(j) = min_tmps[j] + tmps[j]
        // g(p1) = -tmps[p1]
        // cost = (f(j) - k(j) + abs(f(j) + k(j) + 2g(p1)))) / 2
 
        while (pfx[p1 - 1] <= sfx[j] && p1 <= max_tmp_idx) {
            s1.insert(-2 * tmps[p1]);
            ++p1;
        }
 
        // f(p2) = max_tmp - tmps[p2]
        // k(p2) = min_tmps[p2] - tmps[p2]
        // g(j) = tmps[j]
 
        while (p2 < p1 && min_tmps[p2] < min_tmps[j]) {
            s1.erase(s1.find(-2 * tmps[p2]));
 
            int cost = max_tmp - tmps[p2];
            int thres = 2 * tmps[p2] - (max_tmp + min_tmps[p2]);
            auto it = s2.lower_bound(ii{thres, INF});
            if (it == s2.begin() || (*prev(it)).se > cost) {
                it = s2.insert(ii{thres, cost}).fi;
                auto it_n = next(it);
                while (it_n != s2.end() && (*it_n).se >= cost) {
                    s2.erase(it_n);
                    it_n = next(it);
                }
            }
            cost = - min_tmps[p2] + tmps[p2];
            it = s3.lower_bound(ii{thres, -INF});
            if (it == s3.end() || (*it).se > cost) {
                it = s3.insert(ii{thres, cost}).fi;
                if (it != s3.begin()) {
                    auto it_n = prev(it);
                    while ((*it_n).se >= cost) {
                        s3.erase(it_n);
                        if (it == s3.begin()) break;
                        it_n = prev(it);
                    }
                }
            }
            ++p2;
        }
 
        // get answer for p1
        auto it = s1.lower_bound(- 2 * tmps[j] - (max_tmp + min_tmps[j]));
        if (it != s1.end()) {
            ans = min(ans, max(sfx[j], (max_tmp - min_tmps[j] + abs(*it + 2 * tmps[j] + (max_tmp + min_tmps[j]))) / 2));
        }
        if (it != s1.begin()) {
            ans = min(ans, max(sfx[j], (max_tmp - min_tmps[j] + abs(*prev(it) + 2 * tmps[j] + (max_tmp + min_tmps[j]))) / 2));
        }
 
        // get answer for p2
        auto it1 = s2.lower_bound(ii{2 * tmps[j], INF});
        int cost = INF;
        if (it1 != s2.begin()) cost = (*prev(it1)).se;
 
        ans = min(ans, max(sfx[j], cost + tmps[j]));
 
        it1 = s3.lower_bound(ii{2 * tmps[j], -INF});
        cost = INF;
        if (it1 != s3.end()) cost = (*it1).se;
 
        ans = min(ans, max(sfx[j], cost - tmps[j]));
    }
 
    cout << ans;
}
