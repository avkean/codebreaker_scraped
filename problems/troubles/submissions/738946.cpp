#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 1e5 + 5;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = true;
//misread this problem VERY BADLY omd
struct cat{
    int a, b;
    cat(int A, int B){
        a = A;
        b = B;
    }
};
bool cmp(cat A, cat B){
    if(A.a == B.a) return A.b > B.b;
    return A.a > B.a;
}
struct line{
    int m, c;
    line(int M=beeg, int C=beeg){
        m = M;
        c = C;
    }
    int operator()(int x){
        return m * x + c;
    }
};
struct node{
    int S, E, M;
    line V;
    node *l, *r;
    node(int s, int e){
        S = s;
        E = e;
        M = (S + E) >> 1;
        if(S == E) return;
        l = new node(S, M);
        r = new node(M + 1, E);
    }
    void upd(line x){
        if(x(M) < V(M)) swap(x, V);
        if(S == E) return;
        if(x.m > V.m){
            l->upd(x);
        }
        else r->upd(x);
    }
    int qry(int v){
        int guy = V(v);
        if(S == E) return guy;
        if(v <= M) return min(l->qry(v), guy);
        else return min(r->qry(v), guy);
    }
}*seggs;
main(){
	int N;
    cin >> N;
    vector<cat> C;
    for(int i=0;i<N;i++){
        int a, b;
        cin >> a >> b;
        C.push_back({a, b});
    }
    sort(C.begin(), C.end(), cmp);
    vector<cat> D;
    int mx = 0;
    for(int i=0;i<N;i++){
        if(C[i].b > mx){
            mx = C[i].b;
            D.push_back(C[i]);
        }
    }
    seggs = new node(1, 1e6+5);
    int DP[N+5];

    for(int i=0;i<=D.size();i++){
        if(i == 0) DP[i] = 0;
        else{
            cat guy = D[i-1];
            DP[i] = seggs->qry(guy.b);
        }
        if(i != D.size()){
            seggs->upd(line(D[i].a, DP[i]));
        }
    }
    cout << DP[D.size()];
}