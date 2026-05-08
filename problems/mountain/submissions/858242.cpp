
#include <bits/stdc++.h>

using namespace std;

void Init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

typedef long long ll;
struct Node
{
    ll sum = 0;
    long long pref=0, lazy=0;
    bool mark=0;
    Node *l=nullptr,*r =nullptr;
};


ll n;

void apply(Node* u,ll val,ll len)
{
    u->sum=val*len;
    u->pref=max(0LL,u->sum);
    u->lazy=val;
    u->mark=1;
}

void push(Node* u,ll l,ll r)
{

    if (!u->mark||l==r) return;

    ll mid=(l+r)/2;

    if (!u->l) u->l=new Node();
    if (!u->r) u->r=new Node();

    apply(u->l,u->lazy,mid-l+1);
    apply(u->r,u->lazy,r-mid);

    u->mark=0;
}

void pull(Node* u)
{
    ll s1,s2;
    ll h1,h2;

    if (u->l!=nullptr) s1=u->l->sum;
    else s1=0;

    if (u->r!=nullptr) s2=u->r->sum;
    else s2=0;

    if (u->l!=nullptr) h1=u->l->pref;
    else h1=0;

    if (u->r!=nullptr)
        h2=u->r->pref;
    else h2=0;

    u->sum=s1+s2;

    if (h1>s1+h2)
        u->pref=h1;
    else
        u->pref=s1+h2;
}


void update(Node*&u,ll l,ll r,ll ql,ll qr,ll v)
{
    if(!u) u=new Node();
    if(ql<=l&&r<=qr)
    {
        apply(u,v,r-l+1);
        return;
    }
    push(u,l,r);
    ll mid=(l+r)/2;
    if(ql<=mid)update(u->l,l,mid,ql,qr,v);
    if(qr>mid)update(u->r,mid+1,r,ql,qr,v);
    pull(u);
}

ll ride(Node*u,ll l,ll r,ll&h){
    if(!u)return r-l+1;

    if(u->pref<=h){
        h-=u->sum;
        return r-l+1;
    }

    if(l==r)return 0;

    push(u,l,r);

    ll mid=(l+r)/2;

    ll left_pref,left_sum;

    if(u->l)left_pref=u->l->pref;
    else left_pref=0;

    if(u->l)left_sum=u->l->sum;
    else left_sum=0;

    if(left_pref>h)
        return ride(u->l,l,mid,h);

    h-=left_sum;
    return (mid-l+1)+ride(u->r,mid+1,r,h);
}


void Bai()
{
    cin >> n;

    Node* root=nullptr;

    while (true)
    {
        char t;
        cin>>t;

        if (t=='E') break;

        if (t=='I')
        {
            ll a,b,d;
            cin>>a>>b>>d;
            update(root,1,n,a,b,d);
        }
        else if (t=='Q')
        {
            ll h;
            cin>>h;

            ll ans=ride(root,1,n,h);
            cout<<ans<<"\n";
        }
    }
}
int main()
{

    Init();
    Bai();
}
