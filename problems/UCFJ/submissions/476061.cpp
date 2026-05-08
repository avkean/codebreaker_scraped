#include <bits/stdc++.h>
using namespace std;

int N;
int lst[200100];
int last[200100];

struct node{

    int s,e,m;
    long long int active = 0;
    long long int v = 0;
    long long int lazy = 0;
    node *l, *r;

    node(int S, int E){
        s = S;
        e = E;
        m = (s + e + 4)/2 - 2;

        if(s != e){
            l = new node(s,m);
            r = new node(m + 1,e);
        }
    }

    void activate(int i, int k){
        v += lazy * k;
        active += k;

        if(s == e) return;

        if(i <= m){
            l -> activate(i,k);
        }
        else{
            r -> activate(i,k);
        }

        v = l -> v  + r -> v + lazy * active;
    }

    void update(int S, int E, int k){
        if(S <= s && e <= E){
            lazy += k;
            v += active * k;
            return;
        }

        if(S <= m){
            l -> update(S,E,k);
        }
        if(m < E){
            r -> update(S,E,k);
        }

        v = l -> v + r -> v + active * lazy;
    }

    pair<long long int,int> query(int S, int E){
        if(S <= s && e <= E){
            return {v,active};
        }

        pair<long long int, int> ii = {0,0};

        if(S > E) return ii;

        if(S <= m){
            pair<long long int, int> temp = l -> query(S,E);
            ii.first += temp.first;
            ii.second += temp.second;
        }
        if(m < E){
            pair<long long int, int> temp = r -> query(S,E);
            ii.first += temp.first;
            ii.second += temp.second;
        }

        ii.first += ii.second * lazy;
        return ii;
    }

}*root;

int main(){
    int prev[200100];

    scanf(" %d",&N);

    for(int i = 0; i < N; i++){
        scanf(" %d",&lst[i]);
        prev[i] = -1;
    }

    for(int i = 1; i <= N; i++){
        last[i] = -1;
    }

    for(int i = 0; i < N; i++){
        prev[i] = last[lst[i]];
        last[lst[i]] = i;
    }

    root = new node(-1,N - 1);

    long long int ans = 0;

    for(int i = 0; i < N; i++){
        if(prev[i] != -1){
            root -> update(prev[prev[i]],prev[i] - 1, - 1);
            root -> activate(prev[i], -1);
        }

        ans += (root -> query(prev[i], i - 1) ).first;

        root -> update(prev[i], i - 1, 1);
        root -> activate(i,1);
        //printf("%lld\n",ans);
    }

    printf("%lld",ans);

}
/*
7
1 5 3 4 3 2 3


*/
