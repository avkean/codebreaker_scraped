#include <bits/stdc++.h>
using namespace std;

int N;
int Q;
long long int A[500100], B[500100], C[500100];
int t;
long long int h,h1;

struct relu{
    long long int a,b,c;

    long long int operator()(long long int x){
        if(x < a){
            return -1;
        }
        else if(a <= x && x <= b){
            return c;
        }
        else{
            return x - b + c;
        }
    }

    relu operator+(const relu &l){
        relu s = {0,0,0};

        if(l.c < a){
            s.a = a - l.c + l.b;
            s.b = b - l.c + l.b;
            s.c = c;
        }
        else if(a <= l.c && l.c <= b){
            s.a = l.a;
            s.b = b - l.c + l.b;
            s.c = c;
        }
        else{
            s.a = l.a;
            s.b = l.b;
            s.c = c - b + l.c;
        }

        return s;
    }
}up;



struct node{
    int s, e, m;
    relu v;
    node *l,*r;

    node(int S, int E){
        s = S;
        e = E;
        m = (s + e)/2;

        if(s != e){
            l = new node(s,m);
            r = new node(m + 1, e);

            v = (r -> v) + (l -> v);
        }
        else{
            v = {A[s],B[s],C[s]};
        }
    }

    void update(long long int A, long long int B, long long int C, int i){
        if(s == e){
            v = {A,B,C};
            return;
        }

        if(i <= m){
            l -> update(A,B,C,i);
        }
        else{
            r -> update(A,B,C,i);
        }

        v = (r -> v) + (l -> v);
        return;
    }

    pair<pair<long long,int>,bool> query(int i, long long int x){
        if(s == e){
            if(s == i){
                up = v;
                return {{v(x),s},true};
            }
            relu temp = v + up;
            up = temp;
            if(temp(x) == -1){
                return {{0,-1},false};
            }
            else{
                return {{temp(x),s},true};
            }
        }

        if(m < i){
            return r -> query(i, x);
        }

        if(i <= s){
            relu temp = v + up;
            if(temp(x) != -1){
                up = temp;
                return {{temp(x),e},true};
            }

            pair<pair<long long int,int>, bool> ii = l -> query(i,x);

            relu past = up;

            if(ii.second == true){
                pair<pair<long long int, int >, bool> ii1 =  r -> query(i,x);
                up = r -> v + past;
                if(ii1.first.first == 0) return {ii.first,false};
                return ii1;
            }
            else{
                up = r -> v + past;
                return ii;
            }
        }
        else{
            pair<pair<long long int,int>, bool> ii = l -> query(i,x);

            relu past = up;

            if(ii.second == true){
                pair<pair<long long int, int >, bool> ii1 =  r -> query(i,x);
                up = r -> v + past;
                if(ii1.first.first == 0) return {ii.first,false};
                return ii1;
            }
            else{
                up = r -> v + past;
                return ii;
            }
        }

    }
}*root;

int main(){
    scanf(" %d",&N);
    scanf(" %d",&Q);

    for(int i = 1; i <= N; i++){
        scanf(" %lld",&A[i]);
        scanf(" %lld",&B[i]);
        scanf(" %lld",&C[i]);
    }

    root = new node(1,N);
    for(int i = 0; i < Q; i++){
        scanf(" %d",&t);

        if(t == 1){
            scanf(" %lld",&h);
            scanf(" %lld",&A[h]);
            scanf(" %lld",&B[h]);
            scanf(" %lld",&C[h]);

            root -> update(A[h],B[h],C[h], h);
        }
        else if(t == 2){
            scanf(" %lld",&h);
            scanf(" %lld",&h1);

            relu test = {A[h],B[h],C[h]};

            if(test(h1) == -1){
                printf("-1\n");
            }
            else{
                up = {1,1,1};
                auto ans = (root -> query(h,h1)).first;
                printf("%d %lld\n",ans.second, ans.first );
            }
        }
    }


}

/*
4 5
2 4 6
1 1 1
1 1 1
1 2 3
2 2 1
*/
