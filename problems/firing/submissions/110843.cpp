#include <bits/stdc++.h>

using namespace std;

int N, Q;
int p[200005];
int r[200005];
int t[200005];
pair <int, int> id[200005];
vector <int> gang[200005];
set <int> shot[200005];
int survive[200005];
int ans;

int count_survive(int num, int l, int r) {
    if (r <= l) r += gang[num].size();
    return (r - l) / 2;
}

void add(int num, int pos) {
    ans -= survive[num];
    if (shot[num].empty()) {
        shot[num].insert(pos);
        survive[num] = gang[num].size() / 2;
        ans += survive[num];
        return;
    }
    if (shot[num].find(pos) != shot[num].end()) {
        ans += survive[num];
        return;
    }
    set <int>::iterator it = shot[num].lower_bound(pos);
    set <int>::iterator L = it;
    if (L == shot[num].begin()) L = shot[num].end();
    --L;
    set <int>::iterator R = it;
    if (R == shot[num].end()) R = shot[num].begin();
    survive[num] -= count_survive(num, *L, *R);
    survive[num] += count_survive(num, *L, pos);
    survive[num] += count_survive(num, pos, *R);
    ans += survive[num];
    shot[num].insert(pos);
}

void del(int num, int pos) {
    ans -= survive[num];
    if (shot[num].find(pos) == shot[num].end()) {
        ans += survive[num];
        return;
    }
    shot[num].erase(pos);
    if (shot[num].empty()) {
        survive[num] = 0;
        return;
    }
    set <int>::iterator it = shot[num].lower_bound(pos);
    set <int>::iterator L = it;
    if (L == shot[num].begin()) L = shot[num].end();
    --L;
    set <int>::iterator R = it;
    if (R == shot[num].end()) R = shot[num].begin();
    survive[num] += count_survive(num, *L, *R);
    survive[num] -= count_survive(num, *L, pos);
    survive[num] -= count_survive(num, pos, *R);
    ans += survive[num];
}

int main(void) {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    cin >> N;
    for (int i = 1; i <= N; ++i) cin >> p[i], r[p[i]] = i;
    for (int i = 1; i <= N; ++i) cin >> t[i];

    int cur = 0;
    for (int i = 1; i <= N; ++i) if (!id[i].first) {
        ++cur;
        id[i] = make_pair(cur, 0);
        gang[cur].push_back(i);
        int now = p[i];
        while (now != i) {
            id[now] = make_pair(cur, gang[cur].size());
            gang[cur].push_back(now);
            now = p[now];
        }
    }

    for (int i = 1; i <= N; ++i) if (t[i] < t[r[i]]) add(id[i].first, id[i].second);
    cout << ans << '\n';
    cin >> Q;
    int x, y;
    for (int i = 1; i <= Q; ++i) {
        cin >> x >> y;
        assert(1 <= x && x <= N);
        t[x] = y;
        if (t[x] < t[r[x]]) add(id[x].first, id[x].second);
        else del(id[x].first, id[x].second);
        if (t[p[x]] < t[x]) add(id[p[x]].first, id[p[x]].second);
        else del(id[p[x]].first, id[p[x]].second);
        cout << ans << '\n';
    }
}