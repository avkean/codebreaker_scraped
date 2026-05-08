#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    int Q; cin >> Q;
    int extra = 0;
    vector<pair<int, int>> snake;
    for (int i = N; i > 0; i--) {
        snake.push_back({i, 0});
    }
    for (int i = 0; i < Q; i++) {
        int n; cin >> n;
        if (n == 0) {
            int p; cin >> p;
            int P = snake.size() - p + extra;
            cout << snake[P].first << " " << snake[P].second << "\n";
        } else {
            char d; cin >> d;
            int x = snake.size() - 1;
            if (d == 'U') {
                snake.push_back({snake[x].first, snake[x].second + 1});
            } else if (d == 'D') {
                snake.push_back({snake[x].first, snake[x].second - 1});
            } else if (d == 'L') {
                snake.push_back({snake[x].first - 1, snake[x].second});
            } else {
                snake.push_back({snake[x].first + 1, snake[x].second});
            }
        }
    }
    return 0;
}