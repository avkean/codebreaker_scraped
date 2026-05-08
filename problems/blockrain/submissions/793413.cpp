#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
using namespace std;
bool dbg = 0;
const int maxN = 5e5 + 5;
int A[maxN];
int pre[maxN];
struct ele{
    int v, n;
    ele(int V, int N){
        v = V;
        n = N;
    }
};
int par[maxN];
bool ok[maxN];
int curT = 0;
const int INF = 1e18 + 5;
struct ds{
    /*DS
    - upd_time: Update DS to current time
    - next_time: Determine next important time V[0].n or (ceil(pre[S-1] - A[S-1] / V[0].v)). Note case where V has size 1
    - self_bal: Check if A[S-1] > pre[S-1]
    - merge: Merge 2 DS using setmerging
    - s, e, vector<{val, num}> V, prvT
    */
    int prvT, S, E;
    deque<ele> V;
    ds(int s=0){
        S = s;
        E = s;
        prvT = 0;
        V.clear();
    }
    //self_bal: Check if A[S-1] > pre[S-1]
    void self_bal(){
        if(S == 1) return;
        if(A[S-1] >= pre[S-1]){
            V.push_front({A[S-1], 1});
            S--;
            ok[S] = 1;
        }
    }
    //upd_time: Update DS to current time
    void upd_time(){
        int x = curT - prvT;
        debug(x)
        debug("UPD")
        assert(V[0].n > 0);
        while(x > 0){
            // if(dbg){
            //     cout << "V" << '\n';
            //     for(auto x:V) cout << x.v << " " <<  x.n << '\n';
            //     cout << '\n';
            // }
            if(V.size() == 1){
                A[S-1] += (V[0].v - pre[S-1]) * x;
                x = 0;
            }
            else{
                if(V[0].n > x){
                    V[0].n -= x;
                    A[S-1] += (V[0].v - pre[S-1]) * x;
                    x = 0;
                }
                else{
                    A[S-1] += (V[0].v - pre[S-1]) * V[0].n;
                    x -= V[0].n;
                    assert(!V.empty());
                    V.pop_front();
                }
            }
        }
        x = V.size() - 1;
        if(V.size() != 1) V[x].n += curT - prvT;
        else V[x].n = E - S + 1;
        prvT = curT;
        self_bal();
    }
    //next_time: Determine next important time V[0].n or (ceil(pre[S-1] - A[S-1] / V[0].v)). Note case where V has size 1
    int next_time(){
        
        if(S == 1) return INF;
        int num = pre[S-1] - A[S-1];
        assert(num >= 0);
        int denom = V[0].v - pre[S-1];
        if(V.size() == 1){
            if(denom != 0) return (curT + (num + denom - 1) / denom);
            else return (num == 0 ? curT : INF);
        }
        else{
            if(denom == 0) return (num == 0 ? curT: curT + V[0].n);
            else return min(curT + V[0].n, curT + (num + denom - 1) / denom);
        }
    }
};
/*
UFDS
- ok -> stores if ele is a pmax
- merge need to merge the dses
*/
ds dat[maxN];
int find(int x){
    if(par[x] == x) return x;
    return par[x] = find(par[x]);
}
void merge(int x, int y){
    if((!ok[x]) || (!ok[y])) return;
    if(x > y) swap(x, y);
    x = find(x);
    y = find(y);
    if(x == y) return;
    debug(x)
    debug(y)
    assert(x < y);
    if(dat[x].V.size() == 0){
        par[x] = y;
        return;
    }
    else if(dat[y].V.size() == 0){
        par[y] = x;
        return;
    }
    if(dat[x].V.size() > dat[y].V.size()){
        dat[x].E = dat[y].E;
        par[y] = x;
        for(auto a:dat[y].V) dat[x].V.push_back(a);
    }
    else{
        dat[y].S = dat[x].S;
        par[x] = y;
        reverse(dat[x].V.begin(), dat[x].V.end());
        for(auto a:dat[x].V) dat[y].V.push_front(a);
    }
}
main(){
    //init
    int N, X;
    cin >> N >> X;
    for(int i=1;i<=N;i++) cin >> A[i];
    pre[1] = A[1];
    for(int i=2;i<=N;i++) pre[i] = max(pre[i-1], A[i]);
    for(int i=1;i<=N;i++){
        par[i] = i;
        dat[i] = ds(i);
    }
    memset(ok, 0, sizeof(ok));
    debug("init")
    int m = 0;
    multiset<pair<int, int>> M;
    for(int i=1;i<=N;i++){
        m = max(A[i], m);
        if(A[i] == m){
            ok[i] = 1;
            dat[i].V.push_back({A[i], 1});
        }
    }
    for(int i=1;i<N;i++) merge(i, i+1);
    m = 0;
    for(int i=1;i<=N;i++){
        m = max(A[i], m);
        if(A[i] == m){
            debug(par[i])
            if(par[i] == i){
                debug("wot")
                M.insert({dat[i].next_time(), i});
            }
        }
    }
    debug("logic 1")
    /*Plan:
    Logic
    - Maintain multiset M of {time, idx}
    - Update the soonest time. May need > 1 update for each time (rmb gen breakcase for this)
    - For all updated elements, check S-1 and merge if possible. 
    */
    while((*M.begin()).first <= X){
        assert(!M.empty());
        curT = (*M.begin()).first;
        debug(curT)
        vector<pair<int, int>> V;
        for(auto it=M.begin();it != M.end();it++){
            if((*it).first == curT) V.push_back(*it);
            else break;
        }
        for(auto i:V){
            debug(i.first)
            debug(i.second)
            M.erase(i);
        }
        set<int> S;
        for(auto [t, i]:V){
            if(dbg){
                 cout << "[" << dat[i].S << " " << dat[i].E << "]" << '\n';
                cout << "V" << i << '\n';
                for(auto x:dat[i].V) cout << x.v << " " <<  x.n << '\n';
                cout << '\n';
            }
            dat[i].upd_time();
            if(dbg){
                 cout << "[" << dat[i].S << " " << dat[i].E << "]" << '\n';
                cout << "V" << i << '\n';
                for(auto x:dat[i].V) cout << x.v << " " <<  x.n << '\n';
                cout << '\n';
            }
            if(dat[i].S == 1) continue;
            if(ok[dat[i].S - 1]){
                int xx = find(dat[i].S - 1);
                M.erase({dat[xx].prvT - curT + dat[xx].next_time(), xx});
                dat[xx].upd_time();
                merge(dat[i].S - 1, i);
            }
        }
        for(auto [t, i]:V){
            S.insert(find(i));
        }
        debug("one done")
        for(auto i:S){
            debug(i)
            if(dbg){
                cout << "[" << dat[i].S << " " << dat[i].E << "]" << '\n';
                cout << "V" << i << '\n';
                for(auto x:dat[i].V) cout << x.v << " " <<  x.n << '\n';
                cout << '\n';
            }
            M.insert({dat[i].next_time(), i});
            debug(dat[i].next_time())
        }
    }
    //answer extraction
    int res[N+5];
    memset(res, -1, sizeof(res));
    curT = X;
    m = 0;
    for(int i=N;i>=1;i--){
        debug("WTF")
        if(!ok[i]) res[i] = A[i];
        else{
            if(res[i] != -1) continue;
            int x = find(i);
            debug(x)
            debug(i)
            dat[x].upd_time();
            for(int j=dat[x].S;j<=dat[x].E;j++){
                while(dat[x].V[0].n == 0) dat[x].V.pop_front();
                res[j] = dat[x].V[0].v;
                debug(res[j])
                dat[x].V[0].n--;
            }
        }
    }
    for(int i=1;i<=N;i++) cout << res[i] << " ";
}