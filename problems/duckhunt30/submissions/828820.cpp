#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

const int mod = 1000000007;
const int inv2 = (mod + 1) / 2;

struct node {
    int s,e,m;
    int val=0;
    int lazyA=0,lazyB=0;
    node *l=nullptr,*r=nullptr;

    node(int _s,int _e){
        s=_s; e=_e; m=(s+e)/2;
    }

    void mitosis(){
        if(!l){
            l=new node(s,m);
            r=new node(m+1,e);
        }
    }

    void push(int A,int B){
        int n=(e-s+1)%mod;

        int sum_i=((s+e)%mod * n)%mod;
        sum_i=sum_i*inv2%mod;

        val=(val + sum_i*(A%mod))%mod;
        val=(val + n*(B%mod))%mod;

        lazyA=(lazyA+A)%mod;
        lazyB=(lazyB+B)%mod;
    }

    void prop(){
        if(s==e) return;
        if(lazyA==0 && lazyB==0) return;
        mitosis();
        l->push(lazyA,lazyB);
        r->push(lazyA,lazyB);
        lazyA=0;
        lazyB=0;
    }

    void update(int a,int b,int A,int B){
        if(b<s || a>e) return;

        if(a<=s && e<=b){
            push(A,B);
            return;
        }

        prop();
        mitosis();

        l->update(a,b,A,B);
        r->update(a,b,A,B);

        val=(l->val+r->val)%mod;
    }

    int query(int a,int b){
        if(b<s || a>e) return 0;

        if(a<=s && e<=b) return val;

        prop();
        mitosis();

        return (l->query(a,b)+r->query(a,b))%mod;
    }
};

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,q;
    cin>>n>>q;

    node* root=new node(1,n);

    while(q--){
        int t,l,r;
        cin>>t>>l>>r;

        if(t==1){
            int x,y;
            cin>>x>>y;

            int A=x%mod;
            int B=(y - l*x)%mod;
            if(B<0) B+=mod;

            root->update(l,r,A,B);
        }
        else{
            cout<<root->query(l,r)%mod<<endl;
        }
    }
}
