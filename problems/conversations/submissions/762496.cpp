#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> topic(N+1), prevv(N+1), nextv(N+1);
    vector<char> alive(N+1, 0);
    unordered_map<long long, vector<int>> by_topic;
    by_topic.reserve(N * 2);

    int last = 0;
    int cnt = 0;

    for(int q = 0; q < N; q++) {
        int t;
        cin >> t;

        if(t == 1) {
            long long i;
            cin >> i;
            cnt++;
            int idx = cnt;

            topic[idx] = i;
            alive[idx] = 1;

            prevv[idx] = last;
            nextv[idx] = 0;

            if(last)
                nextv[last] = idx;
            last = idx;

            by_topic[i].push_back(idx);
        }
        else if(t == 2) {
            long long i;
            cin >> i;

            auto it = by_topic.find(i);
            if(it != by_topic.end()) {
                auto &lst = it->second;
                for(int idx : lst) {
                    if(alive[idx]) {
                        alive[idx] = 0;
                        int p = prevv[idx];
                        int n = nextv[idx];
                        if(p) nextv[p] = n;
                        if(n) prevv[n] = p;
                        if(last == idx) last = p;
                    }
                }
                lst.clear();
            }
        }
        else if(t == 3) {
            int idx = last;
            if(idx) {
                alive[idx] = 0;
                int p = prevv[idx];
                int n = nextv[idx];
                if(p) nextv[p] = n;
                if(n) prevv[n] = p;
                last = p;
            }
        }
        else { // t == 4
            if(last == 0)
                cout << -1 << "\n";
            else
                cout << topic[last] << "\n";
        }
    }

    return 0;
}