#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 200 + 5;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = false;
int S[maxN];
int T[maxN];
int N, M;
int DP[205][205][405];
struct dat{
    int x, y, c;
    int chr;
    dat(int X=0, int Y=0, int C=0, int Chr=0){
        x = X;
        y = Y;
        c = C;
        chr = Chr;
    }
};
dat prv[205][205][405];
int get(int x, int y, int c){
    debug(x)
    debug(y)
    debug(c)
    x = max(0LL, x);
    y = max(0LL, y);
    if(c > 200) return INF;
    if(c < 0) return INF;
    if(DP[x][y][c] != -1) return DP[x][y][c];
    if(x == 0 && y == 0){
        if(c == 0) return 0;
        DP[x][y][c] = get(x, y, c-1) + 1;
        prv[x][y][c] = dat(x, y, c-1, 1);
        return DP[x][y][c];
    }
    if(S[x] == T[y]){
        int r1 = get(x-1, y-1, c-S[x]) + 1;
        int r2 = get(x, y, c+S[x]) + 1;
        DP[x][y][c] = min(r1, r2);
        if(DP[x][y][c] == r1) prv[x][y][c] = dat(x-1, y-1, c-S[x], S[x]);
        else prv[x][y][c] = dat(x, y, c+S[x], -S[x]);
    }
    else{
        DP[x][y][c] = INF;
        if(x > 0) DP[x][y][c] = min(DP[x][y][c], get(x-1, y, c-S[x]) + 1);
        if(y > 0) DP[x][y][c] = min(DP[x][y][c], get(x, y-1, c-T[y]) + 1);
        if(DP[x][y][c] == get(x-1, y, c-S[x]) + 1) prv[x][y][c] = dat(x-1, y, c-S[x], S[x]);
        else prv[x][y][c] = dat(x, y-1, c-T[y], T[y]);
        if(y == 0 && DP[x][y][c] > get(x, y, c+S[x]) + 1){
            DP[x][y][c] = get(x, y, c+S[x]) + 1;
            prv[x][y][c] = dat(x, y, c+S[x], -S[x]);
        }
        if(x == 0 && DP[x][y][c] > get(x, y, c+T[y]) + 1){
            DP[x][y][c] = get(x, y, c+T[y]) + 1;
            prv[x][y][c] = dat(x, y, c+T[y], -T[y]);
        }
    }
    return DP[x][y][c];
}
main(){
    memset(DP, -1, sizeof(DP));
    string s, t;
    cin >> s >> t;
    N = s.length();
    M = t.length();
    S[0] = 100;
    T[0] = 101;
    for(int i=0;i<N;i++){
        if(s[i] == '(') S[i+1] = 1;
        else S[i+1] = -1;
    }
    for(int i=0;i<M;i++){
        if(t[i] == '(') T[i+1] = 1;
        else T[i+1] = -1;
    }
    cout << get(N, M, 0) << '\n';
    int cx = N;
    int cy = M;
    int cc = 0;
    deque<int> D;
    while(cx != 0 || cy != 0 || cc != 0){
        auto k = prv[cx][cy][cc];
        D.push_front(k.chr);
        cx = k.x;
        cy = k.y;
        cc = k.c;
    }
    for(int i:D){
        cout << (i == 1 ? '(' : ')');
    }
}   