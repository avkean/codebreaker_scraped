#include <bits/stdc++.h>
using namespace std;

int N;
int Q;
vector<int> adjlst[100100];
int cont = 0;
int pre[100100];
int post[100100];
char c;
int u ,v;
map<int,int> mep;
int parent[100100];
bool visited[100100];
vector<pair<int,pair<int,int>>> queries;
int uparent[100100];

int root(int i){
    if(uparent[i] == i) return i;
    return uparent[i] = root(uparent[i]);
}

void connect(int a, int b){
    a = root(a);
    b = root(b);

    uparent[a] = b;
}

void dfs(int i, int p){
    visited[i] = true;
    parent[i] = p;
    pre[i] = cont;

    cont++;

    for(int j : adjlst[i]){
        if(visited[j]) continue;
        dfs(j,i);
    }

    post[i] = cont - 1;
}

struct node{

    int s, e, m;
    node *l, *r;
    int v = 0;

    node(int S, int E){
        s = S;
        e = E;
        m = (s + e)/2;

        l = NULL;
        r = NULL;
    }

    void update(int i){
        v++;

        if(s != e){
            if(l == NULL){
                l = new node(s,m);
                r = new node(m + 1, e);
            }

            if(i <= m) l -> update(i);
            else r -> update(i);
        }
    }

    void updateall(node *c){
        v += c -> v;

        if(c -> l != NULL){
            if(l == NULL){
                l = c -> l;
                r = c -> r;
            }
            else{
                l -> updateall(c -> l);
                r -> updateall(c -> r);
            }
        }
    }

    int query(int S, int E){
        if(S <= s && e <= E) return v;

        int V = 0;

        if(l == NULL) return V;

        if(S <= m) V += l -> query(S,E);
        if(m <  E) V += r -> query(S,E);

        return V;
    }

}*dat[100100];

int main(){

    scanf(" %d",&N);
    scanf(" %d",&Q);

    for(int i = 0; i < Q; i++){
        scanf(" %c",&c);
        scanf(" %d",&u);
        scanf(" %d",&v);

        u--;
        v--;

        if(c == 'A'){
            queries.push_back({1,{u,v}});
            adjlst[u].push_back(v);
            adjlst[v].push_back(u);
        }
        else{
            queries.push_back({0,{u,v}});
        }
    }

    for(int i = 0; i < N; i++){
        visited[i] = false;
        uparent[i] = i;
    }

    for(int i = 0; i < N; i++){
        if(!visited[i]) dfs(i, -1);
    }

    for(int i = 0; i < N; i++){
        dat[i] = new node(0,N-1);
        dat[i] -> update(pre[i]);
    }

    for(int i = 0; i < Q; i++){
        if(queries[i].first){
            u = root(queries[i].second.first);
            v = root(queries[i].second.second);
            if(dat[u] -> v > dat[v] -> v){
                swap(u,v);
            }
            dat[v] -> updateall(dat[u]);
            connect(u,v);
        }
        else{
            u = queries[i].second.first;
            v = queries[i].second.second;
            node *r = dat[root(u)];

            if(v == parent[u]) swap(u,v);

            int total = r -> v;

            printf("%lld\n",(total - r -> query(pre[v],post[v])) * (long long int) (r -> query(pre[v], post[v]))  );
        }
    }
}
