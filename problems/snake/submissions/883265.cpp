#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q, query, p;
    cin >> n >> q;
    deque<pair<int, int>> snake;
    char c;
    //initiate snake position
    //every move, add new coordinates of head in front
    //then pop coordinates of tail
    for (int i = 0; i < n; i++){
        snake.push_back({i+1, 0});
    }
    for (int i = 0; i < q; i++){
        cin >> query;
        if (query == 0){
            cin >> p;
            cout << snake[p-1].first << ' ' << snake[p-1].second << '\n';
        } else {
            cin >> c;
            switch (c){
                case 'R':
                    snake.push_front({snake.front().first + 1, snake.front().second});
                    break;
                case 'L':
                    snake.push_front({snake.front().first - 1, snake.front().second});
                    break;
                case 'U':
                    snake.push_front({snake.front().first, snake.front().second + 1});
                    break;
                case 'D':
                    snake.push_front({snake.front().first, snake.front().second - 1});
                    break;
            }
            snake.pop_back();
        }
    }
    return 0;
}