#include "closing.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 200005;

vector<pair<ll,ll>> adj[maxn];
ll cost1[maxn],cost2[maxn];
bool onmain[maxn];
ll _X,_Y;
void dfs(ll cur,ll p,ll d){
    cost1[cur] = d;
    for(pair<ll,ll> child:adj[cur]) if(child.first!=p){
        dfs(child.first,cur,d+child.second);
    }
    if(cur==_Y) onmain[cur] = true;
    if(cur==_X) return;
    if(onmain[cur]) onmain[p] = true;
}
void dfs2(ll cur,ll p,ll d){
    cost2[cur] = d;
    for(pair<ll,ll> child:adj[cur]) if(child.first!=p){
        dfs2(child.first,cur,d+child.second);
    }
}


priority_queue<array<ll,2>,vector<array<ll,2>>,greater<array<ll,2>>> pq;
priority_queue<ll> pq2;
bool visited[maxn];

vector<array<ll,5>> mush;
int max_score(int N, int X, int Y, long long K,
              std::vector<int> U, std::vector<int> V, std::vector<int> W)
{
    for(int i=0;i<N;i++) adj[i].clear();
    for(int i=0;i<N-1;i++){
        adj[U[i]].push_back({V[i],W[i]});
        adj[V[i]].push_back({U[i],W[i]});
    }
    _X = X;
    _Y = Y;
    memset(onmain,0,sizeof(onmain));
    dfs(X,-1,0);
    dfs2(Y,-1,0);
    for(int i=0;i<N;i++){
        ll mn = min(cost1[i],cost2[i]);
        ll mx = max(cost1[i],cost2[i]);
        cost1[i] = mn;
        cost2[i] = mx-mn;
    }

    ll ans = 0;

    //case 1
    while(!pq.empty()) pq.pop();
    pq.push({0,X});
    pq.push({0,Y});
    memset(visited,0,sizeof(visited));
    ll tmpK = K;
    while(!pq.empty() && pq.top()[0]<=tmpK){
        ll cst = pq.top()[0];
        ll cur = pq.top()[1];
        pq.pop();
        if(visited[cur]) continue;
        visited[cur] = true;
        tmpK -= cst;
        ans++;
        for(pair<ll,ll> child:adj[cur]) if(!visited[child.first]){
            pq.push({cost1[child.first],child.first});
        }
    }

    //case 2
    tmpK = K;
    ll cans = 0;
    for(int i=0;i<N;i++) if(onmain[i]){
        tmpK -= cost1[i];
        cans++;
    }
    if(tmpK<0){
        return ans;
    }
    mush.clear();
    for(int i=0;i<N;i++){
        if(onmain[i]){
            mush.push_back({cost2[i],0,1,cost2[i],0});
        }
        else if(cost1[i]<cost2[i]){
            mush.push_back({cost1[i],0,1,cost1[i],0});
            mush.push_back({cost2[i],0,1,cost2[i],0});
        }
        else{
            mush.push_back(
                {(cost1[i]+cost2[i])/2,
                (cost1[i]+cost2[i])%2,
                2,
                cost2[i],
                cost1[i]}
            );
        }
    }
    sort(mush.begin(),mush.end());
    mush.push_back({-1,0,1,-1});
    while(!pq2.empty()) pq2.pop();
    for(int i=0;i<mush.size()-1;i++){
        ll cst = mush[i][0]*mush[i][2]+mush[i][1];
        if(tmpK < cst){
            if(mush[i][2]==2){
            //take
            ll tmp1 = tmpK;
            tmp1 -= mush[i][0]*2+mush[i][1];
            tmp1 += max(mush[i][3],pq2.top());

            //dont take
            ll j = i;
            ll tmp2 = tmpK;
            while(mush[j][2]!=1) j++;
            if(mush[j][0]==-1) tmp2 = -1;
            else tmp2 -= mush[j][0];

            ll k = i;
            ll tmp3 = -1;
            for(;k<mush.size();k++) if(mush[k][2]==2){
                tmp3 = max(tmp3,tmpK-mush[k][4]);
            }

            if(max(tmp3,max(tmp1,tmp2))>=0){
                cans++;
            }
            break;
            }
        }
        else{
            cans += mush[i][2];
            tmpK -= cst;
            pq2.push(mush[i][3]);
        }
    }
    ans = max(ans,cans);

    return ans;
}

/*int main()
{

    int Q;
    assert(1 == scanf("%d", &Q));

    std::vector<int> N(Q), X(Q), Y(Q);
    std::vector<long long> K(Q);
    std::vector<std::vector<int>> U(Q), V(Q), W(Q);

    for (int q = 0; q < Q; q++)
    {
        assert(4 == scanf("%d %d %d %lld", &N[q], &X[q], &Y[q], &K[q]));

        U[q].resize(N[q] - 1);
        V[q].resize(N[q] - 1);
        W[q].resize(N[q] - 1);
        for (int i = 0; i < N[q] - 1; ++i)
        {
            assert(3 == scanf("%d %d %d", &U[q][i], &V[q][i], &W[q][i]));
        }
    }
    fclose(stdin);

    std::vector<int> result(Q);
    for (int q = 0; q < Q; q++)
    {
        result[q] = max_score(N[q], X[q], Y[q], K[q], U[q], V[q], W[q]);
    }

    for (int q = 0; q < Q; q++)
    {
        printf("%d\n", result[q]);
    }
    fclose(stdout);

    return 0;
}*/