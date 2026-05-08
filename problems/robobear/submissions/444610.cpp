#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <stack>
#include <cmath>
#include <climits>
#include <iomanip>
using namespace std;

#define MOD 1000000007
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()

#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) RFOR(i, 0, n)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

char face[] = "URDL";
int mov[] = {-1, 0, 1, 0};

int main() {
	ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, m, x, y, dir;
    cin>>n>>m;
    vvc maze(n, vc(m));
    REP(i, n) {
        REP(j, m) {
            cin>>maze[i][j];
            if(isalpha(maze[i][j]) && maze[i][j] != 'E') {
                x = i;
                y = j;
                REP(k, 4) {
                    if(maze[i][j] == face[k]) {
                        dir = k;
                    }
                }
            }
        }
    }
	deque<tuple<int, int, int>> dq;
    vector<vvi> dist(n, vvi(m, vi(4, 10000000)));
    dq.pushb({x, y, dir});
    dist[x][y][dir] = 0;
	maze[x][y] = '*';
    int na, nb, nd, dis;
	while(!dq.empty()) {
        auto [a, b, d] = dq.front();
        dq.popf();
        dis = dist[a][b][d];
        na = a + mov[d], nb = b + mov[(d+1)%4];
        //cerr<<a<<' '<<b<<' '<<d<<' '<<na<<' '<<nb<<endl;
        if(na >= 0 && nb >= 0 && na < n && nb < m && maze[na][nb] != '*' && dist[na][nb][d] > dis) {
            dist[na][nb][d] = dis;
            dq.pushf({na, nb, d});
        }
        nd = (d == 0 ? 3 : d - 1);
        if(dist[a][b][nd] > dis + 1) {
            dist[a][b][nd] = dis + 1;
            dq.pushb({a, b, nd});
        }
        nd = (d == 3 ? 0 : d + 1);
        if(dist[a][b][nd] > dis + 1) {
            dist[a][b][nd] = dis + 1;
            dq.pushb({a, b, nd});
        }
	}
	REP(i, n) {
        REP(j, m) {
            if(maze[i][j] == 'E') {
                int ans = 10000000;
                REP(k, 4) {
                    ans = min(ans, dist[i][j][k]);
                }
                cout<<(ans == 10000000 ? -1 : ans);
                return 0;
            }
        }
    }
}
