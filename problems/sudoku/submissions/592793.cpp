#include <bits/stdc++.h>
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
#define rev(x) x, vector<x>, greater<x>

int arr[9][9] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 4, 5, 6},
    {0, 0, 0, 7, 8, 9, 0, 0, 0},
    {0, 0, 2, 0, 0, 5, 0, 0, 0},
    {0, 0, 8, 0, 0, 0, 3, 4, 0},
    {0, 0, 5, 6, 7, 8, 0, 0, 2},
    {0, 9, 0, 0, 3, 4, 0, 0, 7},
    {0, 6, 0, 0, 0, 0, 2, 0, 4},
    {0, 3, 0, 5, 6, 7, 8, 9, 1}
};

int req_row[9], req_col[9];

void swap_row(int a, int b) {
    REP(i, 9) {
        swap(arr[a][i], arr[b][i]);
    }
}

void solve_row(int t) {
    int row[3] = {0, 1, 2};
    int bel[3] = {0, 1, 2};
    REP(i, 3) {
        //cerr<<i+t<<' '<<row[i+t]<<' '<<temp[i]<<endl;
        int f = row[i], g = req_row[i + t] / 3, s = f;
        if(req_row[i + t] != -1 && f != g) {
            swap_row(i + t, bel[g] + t);
            s = row[bel[g]];
            //cerr<<i<<' '<<g<<' '<<bel[g]<<": ";
            swap(row[i], row[bel[g]]);
            swap(bel[f], bel[s]);
        }
        /*
        REP(j, 3) {
            cerr<<row[j]<<' ';
        }
        cerr<<' ';
        REP(j, 3) {
            cerr<<bel[j]<<' ';
        }
        cerr<<endl;
        */
    }
    //cerr<<endl;
}

void swap_col(int a, int b) {
    REP(i, 9) {
        //cerr<<arr[i][a]<<' '<<arr[i][b]<<endl;
        swap(arr[i][a], arr[i][b]);
    }
}

void solve_col(int t) {
    int col[3] = {0, 1, 2};
    int bel[3] = {0, 1, 2};
    REP(i, 3) {
        //cerr<<i+t<<' '<<row[i+t]<<' '<<temp[i]<<endl;
        int f = col[i], g = req_col[i + t] / 3, s = f;
        if(req_col[i + t] != -1 && f != g) {
            swap_col(i + t, bel[g] + t);
            s = col[bel[g]];
            //cerr<<i<<' '<<g<<' '<<bel[g]<<": ";
            swap(col[i], col[bel[g]]);
            swap(bel[f], bel[s]);
        }
        /*
        REP(j, 3) {
            cerr<<row[j]<<' ';
        }
        cerr<<' ';
        REP(j, 3) {
            cerr<<bel[j]<<' ';
        }
        cerr<<endl;
        */
    }
    //cerr<<endl;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    memset(req_row, -1, sizeof(req_row));
    memset(req_col, -1, sizeof(req_col));
    REP(i, 9) {
        REP(j, 9) {
            char c;
            cin>>c;
            if(c == '1') {
                req_row[i] = j;
                req_col[j] = i;
            }
        }
    }
    REP(i, 3) {
        solve_row(i * 3);
    }
    REP(i, 3) {
        solve_col(i * 3);
    }
    /*
    REP(i, 3) {
        REP(j, 3) {
            cerr<<row[i*3+j]<<' ';
        }
    }*/
    REP(i, 9) {
        REP(j, 9) {
            cout<<arr[i][j]<<' ';
        }
        cout<<endl;
    }
}
