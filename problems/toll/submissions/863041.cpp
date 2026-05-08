#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<vector<int> > n1;
int k;
struct yay{
    vector<vector<int> > hi;
    yay():
        hi(k,vector<int>(k,1e9)){}

};
yay f(yay a, yay b,int x,int y){

    yay yay1;
    for (int i = 0;i<k;i++){
        for (int j = 0;j<k;j++){
            for (int j1 = 0;j1<k;j1++){
                for (int j2 = 0;j2<k;j2++){
       
                    yay1.hi[i][j2] = min(yay1.hi[i][j2],a.hi[i][j]+n1[x-(k-1-j)][j1]+b.hi[j1][j2]);
                }
            }
        }
    }
    return yay1;
}
struct node{
    int s,e,m;
    yay yay1;
    node *l,*r;
    node(int _s,int _e):
        s(_s),e(_e),m((_s+_e)/2),yay1(){
            if (s!=e){
            l = new node(s,m);
            r = new node(m+1,e);
            }
            else{
                for (int i = 0;i<k;i++){
                    yay1.hi[i][i]=0;
                }
            }
        }
    void build(){
        if (s==e) return;
        l->build();
        r->build();

        yay1 = f(l->yay1,r->yay1,(l->e+1)*(k)-1,(r->s)*k);
    }
    yay query(int a,int b){
        if (a<=s and e<=b) return yay1;
        if (a>m) return r->query(a,b);
        if (m>=b) return l->query(a,b);
        return f(l->query(a,b),r->query(a,b),(l->e+1)*(k)-1,(r->s)*k);


    }

};
signed main(){
    int n,q,m;
    cin>>k>>n>>m>>q;
    n1.resize(n);
    for (int i = 0;i<n;i++){
        n1[i].assign(k,1e9);
    }
    for (int i = 0;i<m;i++){
        int a,b,c;
        cin>>a>>b>>c;
        n1[a][b%k] = c;
    }
    node *root = new node(0,n/k);
    root->build();
    for (int i = 0;i<q;i++){
        int a,b;
        cin>>a>>b;
        if (a/k==b/k){
            cout<<-1<<"\n";
            continue;
        }
        yay ans = root->query(a/k,b/k);
        if (ans.hi[a%k][b%k]==1e9) cout<<-1<<"\n";
        else cout<<ans.hi[a%k][b%k]<<"\n";
    }





    return 0;

    }
