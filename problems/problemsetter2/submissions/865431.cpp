#include <bits/stdc++.h>
using namespace std;
#define int long long
int32_t main() {
	int c, p; cin >> c >> p;
    vector<pair<int,int>> contest;
    vector<pair<int,int>> problem;
    for (int i = 0; i < c; i++) {
        int m, s; cin >> m >> s;
        contest.push_back({m, s});
    }
    for (int i = 0; i < p; i++) {
        int q, d; cin >> q >> d;
        problem.push_back({q, d});
    }
    sort(contest.begin(), contest.end());
    sort(problem.begin(), problem.end());
    priority_queue<int> maxd;
    priority_queue<int> maxs;
    int res = 0;
    for (int i = 0, j = 0; i < p; i++) {
        while (j < c && contest[j].first <= problem[i].first) {
            maxs.push(contest[j].second);
            j++;
        }
        if (!maxs.empty() && maxs.top() > problem[i].second && (maxd.empty() || maxs.top() > maxd.top())) {
            res += maxs.top() - problem[i].second;
            maxs.pop();
            maxd.push(problem[i].second);
        }
        else if (!maxd.empty() && maxd.top() > problem[i].second) {
            res += maxd.top() - problem[i].second;
            maxd.push(problem[i].second);
            maxd.pop();
        }
    }
    cout << res;
}
