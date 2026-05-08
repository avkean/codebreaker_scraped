#include <bits/stdc++.h>
using namespace std;
 
#define ll long long
#define ii pair<ll,ll>
#ifndef DEBUG
#define cerr if (0) cerr
#endif
const ll inf=3e18;
const ll mod=1e9+7;
const ll maxn=4e5+5;
 
 
set<ii> open;
struct node{
    ll s,e,m,val;
    node *l,*r;
    node(ll _s, ll _e):s(_s),e(_e),m((s+e)>>1),val(0){
        if (s!=e) l=new node(s,m),r=new node(m+1,e);
    }
    void upd(ll p, ll v){
        if (s==e){
            val=v%mod;
            return;
        }
        if (p>m) r->upd(p,v);
        else l->upd(p,v);
        val=(l->val+r->val)%mod;
    }
    ll query(ll x, ll y){
        if (x<=s && e<=y) return val;
        if (x>m) return r->query(x,y);
        if (y<=m) return l->query(x,y);
        return (l->query(x,y)+r->query(x,y))%mod;
    }
}*valves,*valves2;
struct node2{
    ll s,e,m,flag;
    tuple<ll,ll,ll,ll> rmq;
    ll sum,len;
    node2 *l,*r;
    node2(ll _s,ll _e):s(_s),e(_e),m((s+e)/2),flag(0),len(1){
        sum=(-inf%mod)*((e-s+1))%mod;
        sum%=mod;
        rmq={-inf,0,1,s};
        if (s!=e)
            l=new node2(s,m),r=new node2(m+1,e);
    }
    ~node2(){
        delete l;
        delete r;
    }
    void propagate(){
        if (!flag) return;
        sum+=(valves2->query(s,e)*flag)%mod;
        sum%=mod;
        get<0>(rmq)+=flag;
        if (e==s){
            flag=0;
            return;
        }
        l->flag+=flag;
        r->flag+=flag;
        flag=0;
    }
    void upd(ll x, ll y, ll v){
        if (x<=s && e<=y){
            flag+=v;
            return;
        }
        if (x>m){
            r->upd(x,y,v);
        }
        else if (y<=m){
            l->upd(x,y,v);
        }
        else{
            l->upd(x,y,v),r->upd(x,y,v);
        }
        l->propagate(); r->propagate();
        sum=l->sum+r->sum;
        sum%=mod;
        rmq=max(l->rmq,r->rmq);
    }
    void pupd(ll p, ll v){
        if (v==0) return;
        if (s==e){
            ll a,b,c,d;
            tie(a,b,c,d)=rmq;
            sum+=v;
            sum%=mod;
            ll tot=a*c+b+v;
            if (len!=0) {
                a = tot / len;
                b = (tot%len+len) % len;
                a -=((tot%len)<0);
            } else{
                a=-inf,b+=v;
            }
            rmq={a,b,c,d};
            return;
        }
        if (p>m) r->pupd(p,v);
        else l->pupd(p,v);
        l->propagate(),r->propagate();
        sum=l->sum+r->sum;
        sum%=mod;
        rmq=max(l->rmq,r->rmq);
    }
    void reopen(ll p, ll h, ll newL){
        if (s==e){
            if (newL==0){
                rmq={-inf,0,0,s};
            }
            else
                rmq={h/newL+(((h<0)&&(h%newL)==0)?0:1),h%newL,newL,s};
            sum=h;
            sum%=mod;
            return;
        }
        if (p>m) r->reopen(p,h,newL);
        else l->reopen(p,h,newL);
        l->propagate(),r->propagate();
        sum=l->sum+r->sum;
        sum%=mod;
        rmq=max(l->rmq,r->rmq);
    }
    void rebase(ll p, ll newL){
        if (s==e){
            ll a,b,c,d;
            tie(a,b,c,d)=rmq;
            ll tot=a*c+b;
            len=newL;
            if (len!=0) {
                a = tot / len;
                b = (tot%len+len) % len;
                a -= ((tot%len)<0);
            } else{
                a=-inf,b=tot;
            }
            rmq={a,b,newL,s};
            return;
        }
        if (p>m) r->rebase(p,newL);
        else l->rebase(p,newL);
        l->propagate(),r->propagate();
        rmq=max(l->rmq,r->rmq);
    } //sum doesnt change
    ll querySum(ll x, ll y){
        propagate();
        if (x<=s && e<=y){
            return sum;
        }
        if (x>m){
            return r->querySum(x,y);
        } else if (y<=m){
            return l->querySum(x,y);
        } else{
            return (l->querySum(x,y)+r->querySum(x,y))%mod;
        }
    }
    tuple<ll,ll,ll,ll> queryMax(ll x, ll y){
        propagate();
        if (x<=s && e<=y){
            return rmq;
        }
        if (x>m){
            return r->queryMax(x,y);
        } else if (y<=m){
            return l->queryMax(x,y);
        } else{
            return max(l->queryMax(x,y),r->queryMax(x,y));
        }
    }
}*root;
map<ll,ll> nxt;
ii findNext(ll x){
    ii ans=*nxt.lower_bound(x);
    if (ans.first==x) return ans;
    if (ans.first-ans.second>=x) ans={x,1};
    return ans;
}
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    ll n,q;
    cin>>n>>q;
    valves=new node(1,n);
    valves2=new node(1,n);
    root=new node2(1,n);
    ll a,l,r,d;
    for (int i=1;i<=n;i++){
        valves->upd(i,inf);
        valves2->upd(i,1);
    }
    nxt.emplace(n,1);
    open.emplace(n+1,inf);
    for (int i=0;i<q;i++){
        cin>>a;
        if (a==1){
            cin>>l>>r>>d;
            ii nl=findNext(l);
            ii nr=findNext(r);
            root->upd(nl.first,nr.first,d);
            root->pupd(nr.first,-d*(nr.first-r));
            root->pupd(nl.first,-d*(l-(nl.first-nl.second+1)));
        }
        if (a==2){
            cin>>l>>d;
            ll prev=open.lower_bound(make_pair(l,-1))->second;
            if (open.lower_bound(make_pair(l,-1))->first!=l) prev=inf;
            open.emplace(l,d);
            ii nr=findNext(l);
            if (d<prev){
                root->pupd(nr.first,prev-d);
                valves->upd(l,d);
            }
        }
        if (a==3){
            cin>>l>>d;
            ll prev=open.lower_bound(make_pair(l,-1))->second;
            open.erase(make_pair(l,d));
            ll newH=open.lower_bound(make_pair(l,-1))->second;
            if (open.lower_bound(make_pair(l,-1))->first!=l) newH=inf;
            valves->upd(l,newH);
            ii nr=findNext(l);
            if (prev==d && nr.first!=l){ //check if it overflows
                nxt.erase(nr.first);
                nxt.emplace(nr.first,nr.first-l);
                nxt.emplace(l,l-(nr.first-nr.second));
                root->querySum(l,l);
                root->querySum(nr.first,nr.first);
                root->rebase(nr.first,nr.first-l);
                root->rebase(l,l-(nr.first-nr.second));
                root->pupd(l,d-newH);
                valves2->upd(l,nr.second+l-nr.first);
                valves2->upd(nr.first,nr.first-l);
            } else if (prev==d){
                root->pupd(l,d-newH);
            }
        }
        if (a==4){
            cin>>l>>r;
            cout<<((valves->query(l,r)+root->querySum(l,r))%mod+mod)%mod<<endl;
        }
        while (true){
            ll a,b,c,d;
            tie(a,b,c,d)=root->queryMax(1,n);
            if (a<0) break;
            nxt.erase(d);
            ii nr=findNext(d+1);
            nxt.erase(nr.first);
            nr.second+=c;
            ll overflow=a*c+b;
            root->pupd(nr.first,overflow);
            root->querySum(nr.first,nr.first);
            root->querySum(d,d);
            root->rebase(nr.first,nr.second);
            root->reopen(d,0,0);
            valves2->upd(d,0);
            valves2->upd(nr.first,nr.second);
            nxt.emplace(nr);
        }
    }
    return 0;
}