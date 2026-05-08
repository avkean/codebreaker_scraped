#include <bits/stdc++.h>
using namespace std;
const int MOD = 1000000007;
using ll = long long;

// fast exponentiation
ll modpow(ll a, ll e=MOD-2){
    ll r=1;
    while(e){
        if(e&1) r=r*a%MOD;
        a=a*a%MOD; e>>=1;
    }
    return r;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;
    vector<pair<int,int>> B(k);
    for(int i=0;i<k;i++){
        cin >> B[i].first >> B[i].second;
        --B[i].first; --B[i].second;
    }

    // factorials + invfacts
    vector<ll> fact(n+1,1), invf(n+1,1);
    for(int i=1;i<=n;i++) fact[i]=fact[i-1]*i%MOD;
    invf[n]=modpow(fact[n]);
    for(int i=n;i>0;i--) invf[i-1]=invf[i]*i%MOD;
    auto C = [&](int a,int b)->ll{
        if(b<0||b>a) return 0;
        return fact[a]*invf[b]%MOD*invf[a-b]%MOD;
    };

    ll U=0, U_no_main=0, U_no_anti=0, U_no_both=0;
    int Smax = 1<<k;
    vector<bool> rowUsed(n), colUsed(n);

    for(int mask=0; mask<Smax; mask++){
        // mark which blacks are in S
        fill(rowUsed.begin(), rowUsed.end(), false);
        fill(colUsed.begin(), colUsed.end(), false);
        bool ok=true;
        int s=0;
        bool has_main_black=false, has_anti_black=false;
        for(int i=0;i<k;i++){
            if(mask & (1<<i)){
                s++;
                int r=B[i].first, c=B[i].second;
                if(rowUsed[r]||colUsed[c]){ ok=false; break; }
                rowUsed[r]=colUsed[c]=true;
                if(r==c) has_main_black = true;
                if(r+c==n-1) has_anti_black = true;
            }
        }
        if(!ok) continue;
        int t = n - s;
        ll sign = (s&1 ? MOD-1 : 1);

        // 1) U: total perms on remainder
        U = (U + sign * fact[t]) % MOD;

        // 2) U_no_main: IE over remaining main‑diag slots
        ll cnt_no_main = 0;
        if(!has_main_black){
            int m=0;
            for(int i=0;i<n;i++)
                if(!rowUsed[i] && !colUsed[i])
                    m++;
            for(int j=0;j<=m;j++){
                ll term = C(m,j) * fact[t-j] % MOD;
                if(j&1) cnt_no_main = (cnt_no_main + MOD - term)%MOD;
                else      cnt_no_main = (cnt_no_main + term)%MOD;
            }
        }
        U_no_main = (U_no_main + sign * cnt_no_main) % MOD;

        // 3) U_no_anti: IE over remaining anti‑diag slots
        ll cnt_no_anti = 0;
        if(!has_anti_black){
            vector<int> anti;
            for(int i=0;i<n;i++){
                if(!rowUsed[i] && !colUsed[n-1-i])
                    anti.push_back(i);
            }
            int u = anti.size();
            for(int q=0;q<=u;q++){
                ll term = C(u,q) * fact[t-q] % MOD;
                if(q&1) cnt_no_anti = (cnt_no_anti + MOD - term)%MOD;
                else     cnt_no_anti = (cnt_no_anti + term)%MOD;
            }
        }
        U_no_anti = (U_no_anti + sign * cnt_no_anti) % MOD;

        // 4) U_no_both: rook‑polynomial on both diag edges
        ll cnt_no_both = 0;
        if(!has_main_black && !has_anti_black){
            struct E{int r,c;};
            vector<E> F;
            // main diag edges
            for(int i=0;i<n;i++){
                if(!rowUsed[i] && !colUsed[i])
                    F.push_back({i,i});
            }
            // anti diag edges
            for(int i=0;i<n;i++){
                if(i!=n-1-i && !rowUsed[i] && !colUsed[n-1-i])
                    F.push_back({i,n-1-i});
            }
            int Ecount = F.size();
            vector<vector<int>> adj(Ecount);
            for(int i=0;i<Ecount;i++){
                for(int j=i+1;j<Ecount;j++){
                    if(F[i].r==F[j].r || F[i].c==F[j].c){
                        adj[i].push_back(j);
                        adj[j].push_back(i);
                    }
                }
            }
            vector<bool> seen(Ecount,false);
            vector<ll> Rdiag(1,1);
            for(int i=0;i<Ecount;i++){
                if(seen[i]) continue;
                queue<int>q;
                q.push(i); seen[i]=true;
                vector<int> comp;
                while(!q.empty()){
                    int u0=q.front(); q.pop();
                    comp.push_back(u0);
                    for(int w:adj[u0]){
                        if(!seen[w]){
                            seen[w]=true;
                            q.push(w);
                        }
                    }
                }
                int m = comp.size();
                vector<ll> Rcomp(m+1,0);
                for(int msk=0; msk<(1<<m); msk++){
                    int bc = __builtin_popcount(msk);
                    static int rr[8], cc[8];
                    int idx=0;
                    bool ok2=true;
                    for(int b=0;b<m;b++){
                        if(msk & (1<<b)){
                            rr[idx]=F[comp[b]].r;
                            cc[idx]=F[comp[b]].c;
                            idx++;
                        }
                    }
                    for(int x=0;x<idx && ok2;x++){
                        for(int y=x+1;y<idx;y++){
                            if(rr[x]==rr[y]||cc[x]==cc[y]){
                                ok2=false; break;
                            }
                        }
                    }
                    if(ok2) Rcomp[bc]=(Rcomp[bc]+1)%MOD;
                }
                vector<ll> newR(Rdiag.size()+m,0);
                for(int a=0;a<(int)Rdiag.size();a++){
                    for(int b=0;b<=m;b++){
                        newR[a+b]=(newR[a+b]+Rdiag[a]*Rcomp[b])%MOD;
                    }
                }
                Rdiag.swap(newR);
            }
            for(int j=0;j<(int)Rdiag.size() && j<=t;j++){
                ll term = Rdiag[j]*fact[t-j]%MOD;
                if(j&1) cnt_no_both=(cnt_no_both+MOD-term)%MOD;
                else     cnt_no_both=(cnt_no_both+term)%MOD;
            }
        }
        U_no_both = (U_no_both + sign * cnt_no_both) % MOD;
    }

    ll ans = (U - U_no_main - U_no_anti + U_no_both) % MOD;
    if(ans<0) ans+=MOD;
    cout << ans << "\n";
    return 0;
}
