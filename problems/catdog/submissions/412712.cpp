#include <bits/stdc++.h>
//#define int long long
#define pii pair<int, int>
#define ti3 tuple<int, int, int>
using namespace std;
// I think I've become an adult but still, my heart beats the moment I take one step  ~ Baek Jiheon, Attitude
struct dat{
    int arr[2][2];
    // 0 - cat, 1 - dog
    // arr[0][1]: s has cat, e has dog
    dat(){
        for (int i = 0; i <= 1; i++) for (int j = 0; j <= 1; j++) arr[i][j] = 1e9;
    }
    dat operator+ (dat &other){
        dat ret;
        for (int a = 0; a <= 1; a++) for (int b = 0; b <= 1; b++) for (int c = 0; c <= 1; c++) for (int d = 0; d <= 1; d++){
            ret.arr[a][d] = min(ret.arr[a][d], arr[a][b] + other.arr[c][d] + (b != c));
        }
        return ret;
    }
    int getMin(){
        return min({arr[0][0], arr[0][1], arr[1][0], arr[1][1]});
    }
    int cat(){
        return min({arr[0][0], arr[0][1], arr[1][0] + 1, arr[1][1] + 1});
    }
    int dog(){
        return min({arr[0][0] + 1, arr[0][1] + 1, arr[1][0], arr[1][1]});
    }
};
struct node{
    int s, e, m;
    dat val;
    node *l, *r;
    node (int s, int e): s(s), e(e), m((s+e)/2){
        if (s != e){
            l = new node(s, m);
            r = new node(m+1, e);
            val = l->val + r->val;
        } else {
            val.arr[0][0] = val.arr[1][1] = 0;
            val.arr[1][0] = val.arr[0][1] = 1e9;
        }
    }
    void upd(int x, int dc, int dd){
        if (s==e){
            val.arr[0][0] += dc;
            val.arr[1][1] += dd;
        } else {
            if (x > m) r->upd(x, dc, dd);
            else l->upd(x, dc, dd);
            val = l->val + r->val;
        }
    }
} *root[100001];

vector<int> adjlist[100001];
int heavy[100001], sz[100001], par[100001];
int dfs(int x, int p){
    sz[x] = 1;
    par[x] = p;
    pii maxsz = {0, -1};
    for (auto i : adjlist[x]) if (i != p){
        int csz = dfs(i, x);
        maxsz = max(maxsz, pii(csz, i));
        sz[x] += csz;
    }
    heavy[x] = maxsz.second;
    return sz[x];
}

int pre[100001], head[100001];
int ctr = 0;
void decomp(int x, int hp){
    ctr++;
    pre[x] = ctr;
    head[x] = hp;
    if (heavy[x] != -1) decomp(heavy[x], hp);
    else root[hp] = new node(pre[hp], pre[x]);
    for (auto i : adjlist[x]) if (i != par[x] && i != heavy[x]){
        decomp(i, i);
    }
}

int curr[100001];
int update(int x, int type){ // 0 - cat, 1 - dog, other - cancel
    int dc = 0, dd = 0;
    if (type == 0) dd = 1e9;
    else if (type == 1) dc = 1e9;
    else {
        dd = (curr[x]==0?-1e9:0);
        dc = (curr[x]==1?-1e9:0);
    }
    curr[x] = type;
    int curr = x;
    while (curr != -1){
        dat bef = root[head[curr]]->val;
        int befc = bef.cat(), befd = bef.dog();
        root[head[curr]]->upd(pre[curr], dc, dd);
        dat aft = root[head[curr]]->val;
        int aftc = aft.cat(), aftd = aft.dog();
        dc = aftc - befc;
        dd = aftd - befd;
        curr = par[head[curr]];
    }
    return root[1]->val.getMin();
} 


void initialize(int N, vector<int> A, vector<int> B){
    for (int i = 0; i < N-1; i++){
        adjlist[A[i]].push_back(B[i]);
        adjlist[B[i]].push_back(A[i]);
    }
    dfs(1, -1);
    decomp(1, 1);
}

int cat(int v){
    return update(v, 0);
}

int dog(int v){
    return update(v, 1);
}

int neighbor(int v){
    return update(v, 2);
}