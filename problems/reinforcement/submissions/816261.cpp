#include <bits/stdc++.h>
#define int long long
using namespace std;
using vi = vector<int>;
using pii = pair<int,int>;

#define all(x) (x).begin(), (x).end()
int h,w,a,b,r;
vector<vi> d;
vector<string> c;



const int inf = numeric_limits<int>::max();

struct Point
{
    int x;
    int y;
    int tred;
    int tblue;
    Point(int xx, int yy, int ta, int tb) : x(xx), y(yy), tred(ta), tblue(tb) {;}

    bool operator<(const Point& other) const
    {
        return x < other.x;
    }
    void p()
    {
        cerr << x << ' ' << y << ' ' << '\n';
    }

};
using pip = pair<int, Point>;


int mod4(int a, int b)
{
    int r = a+b;
    if(r >= 4) r-=4;
    return r;
}


const pair<int, int> nxt[4]  = {
    {-1, 0},
    {0,  1},
    {1,  0},
    {0, -1}
};
inline int ridx(Point p)
{
    return p.tred*4+p.tblue;
}

int nxtdir(Point p)
{
    auto [row, col, tred, tblue] = p;
    char color = c[row][col];
    int dir = d[row][col];
    if(color == 'R') dir = mod4(dir, tred);
    else if(color == 'B') dir = mod4(dir, tblue);
    return dir;
}

vector<pip> adj(Point p, int k)
{
    vector<pip> ans;
    int next = nxtdir(p);
    char color = c[p.x][p.y];
    for(int i = 0; i < 4; ++i)
    {
        int nx = p.x + nxt[i].first;
        int ny = p.y + nxt[i].second;
        if(0 <= nx && nx < h && 0 <= ny && ny < w)
        {
            int ntred = p.tred;
            int ntblue = p.tblue;

            if (color == 'R') ntblue = mod4(ntblue, 1);
            else if(color == 'B') ntred = mod4(ntred, 1);

            int cost = k;
            if(i == next) cost = 1;
            if(cost >= 0) ans.push_back({cost, Point(nx, ny, ntred, ntblue)});
        }
    }
    return ans;
}


bool check(int k)
{
    vector<vector<vi>> dist(h, vector<vi>(w, vi(16, inf)));
    dist[a][b][0] = 0;
    priority_queue<pip, vector<pip>, greater<pip>> pq;

    pq.push({0, Point(a,b,0,0)});
    while(!pq.empty())
    {
        Point v = pq.top().second;
        int ccc =  pq.top().first;
        pq.pop();
        if(dist[v.x][v.y][ridx(v)]!= ccc) continue;
        //v.p();
        //cerr << dist[v.x][v.y][v.t] << '\n';

        for(auto edge : adj(v, k))
        {
            int w = edge.first;
            //cerr << nx << ' ' << ny << ' ' << nt << '\n';
            //if(w != 1) continue;
            Point u = edge.second;
            if(dist[v.x][v.y][ridx(v)] + w < dist[u.x][u.y][ridx(u)])
            {
                dist[u.x][u.y][ridx(u)] = dist[v.x][v.y][ridx(v)] + w;
                pq.push({dist[u.x][u.y][ridx(u)], u});
            }
        }
    }
    for(int i = 0; i < h; ++i)
    {
        for(int j = 0; j < w; ++j)
        {
            auto mi = *min_element(all(dist[i][j]));
            if(mi >= r) return false;
        }
    }
    return true;
}

int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> h >> w >> a >> b >> r;
    d.resize(h, vi(w));
    vector<string> id(h);
    for(auto &i : id) cin >> i;
    for(int i = 0; i < h; ++i)
    {
        for(int j = 0; j < w; ++j)
        {
            int ch = id[i][j];
            if(ch == '^') d[i][j] = 0;
            if(ch == '>') d[i][j] = 1;
            if(ch == 'v') d[i][j] = 2;
            if(ch == '<') d[i][j] = 3;
        }
    }
    c.resize(h);
    for(auto &i : c) cin >> i;
    if(check(-2))
    {
        cout << -2;
        return 0;
    }
    int l = 0;
    int r = 1e9+1;
    while(l < r)
    {
        int k = l + (r-l) / 2;
        if(check(k)) l=k+1;
        else r = k;
    }
    cout << l-1;
}
