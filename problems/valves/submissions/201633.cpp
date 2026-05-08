#include <bits/stdc++.h>
using namespace std;
 
#define ll __int128
 
#define ll long long
#define ii pair<ll,ll>
#ifndef DEBUG
#define cerr if (0) cerr
#endif
const ll inf=3e18;
const ll mod=1e9+7;
const ll maxn=5e5+5;
 
 
set<ll> open[maxn];
struct node{
    ll s,e,m,val;
    node *l,*r;
    node(ll _s, ll _e):s(_s),e(_e),m((s+e)>>1),val(0){
        if (s!=e) l=new node(s,m),r=new node(m+1,e);
    }
    void upd(ll p, ll v){
        if (s==e){
            val=v;
            return;
        }
        if (p>m) r->upd(p,v);
        else l->upd(p,v);
        val=(l->val+r->val);
    }
    ll query(ll x, ll y){
        if (x<=s && e<=y) return val;
        if (x>m) return r->query(x,y);
        if (y<=m) return l->query(x,y);
        return (l->query(x,y)+r->query(x,y));
    }
}*valves,*valves2;
struct node2{
    ll s,e,m,flag;
    tuple<ll,ll,ll,ll> rmq;
    ll sum,len;
    node2 *l,*r;
    node2(ll _s,ll _e):s(_s),e(_e),m((s+e)/2),flag(0),len(1){
        sum=(-inf)*(e-s+1);
        rmq={-inf,0,1,s};
        l= nullptr;
        r= nullptr;
    }
    ~node2(){
        delete l;
        delete r;
    }
    void create(){
        if (s!=e)
            l=new node2(s,m),r=new node2(m+1,e);
    }
    void propagate(){
        if (!flag) return;
        sum+=valves2->query(s,e)*flag;
        get<0>(rmq)+=flag;
        if (e==s){
            flag=0;
            return;
        }
        if (!l) create();
        l->flag+=flag;
        r->flag+=flag;
        flag=0;
    }
    void upd(ll x, ll y, ll v){
        if (x<=s && e<=y){
            flag+=v;
            return;
        }
        if (!r) create();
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
        rmq=max(l->rmq,r->rmq);
    }
    void pupd(ll p, ll v){
        if (v==0) return;
        if (s==e){
            ll a,b,c,d;
            tie(a,b,c,d)=rmq;
            sum+=v;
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
        if (!r) create();
        if (p>m) r->pupd(p,v);
        else l->pupd(p,v);
        l->propagate(),r->propagate();
        sum=l->sum+r->sum;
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
            return;
        }
        if (!r) create();
        if (p>m) r->reopen(p,h,newL);
        else l->reopen(p,h,newL);
        l->propagate(),r->propagate();
        sum=l->sum+r->sum;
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
        if (!r) create();
        if (p>m) r->rebase(p,newL);
        else l->rebase(p,newL);
        l->propagate(),r->propagate();
        rmq=max(l->rmq,r->rmq);
    } //sum doesnt change
    ll querySum(ll x, ll y){
        if (!l) create();
        propagate();
        if (x<=s && e<=y){
            return sum;
        }
        if (x>m){
            return r->querySum(x,y);
        } else if (y<=m){
            return l->querySum(x,y);
        } else{
            return (l->querySum(x,y)+r->querySum(x,y));
        }
    }
    tuple<ll,ll,ll,ll> queryMax(ll x, ll y){
        if (!l) create();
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
int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int n,q;
    cin>>n>>q;
    valves=new node(1,n);
    valves2=new node(1,n);
    root=new node2(1,n);
    long long a,l,r,d;
    for (int i=1;i<=n;i++){
        nxt.emplace(i,1);
        open[i].emplace(inf);
        valves->upd(i,inf);
        valves2->upd(i,1);
    }
    for (int i=0;i<q;i++){
        cin>>a;
        if (a==1){
            cin>>l>>r>>d;
            ii nl=*nxt.lower_bound(l);
            ii nr=*nxt.lower_bound(r);
            root->upd(nl.first,nr.first,d);
            root->querySum(nl.first,nl.first);
            root->querySum(nr.first,nr.first);
            root->pupd(nr.first,-d*(nr.first-r));
            root->pupd(nl.first,-d*(l-(nl.first-nl.second+1)));
        }
        if (a==2){
            cin>>l>>d;
            ll prev=*open[l].begin();
            open[l].emplace(d);
            ii nr=*nxt.lower_bound(l);
            root->pupd(nr.first,prev-*open[l].begin());
            valves->upd(l,*open[l].begin());
        }
        if (a==3){
            cin>>l>>d;
            ll prev=*open[l].begin();
            open[l].erase(d);
            valves->upd(l,*open[l].begin());
            if (prev==d && nxt.find(l)==nxt.end()){ //check if it overflows
                ll newH=*open[l].begin();
                ii nr=*nxt.lower_bound(l);
                nxt.erase(nr.first);
                nxt.emplace(nr.first,nr.first-l);
                nxt.emplace(l,l-(nr.first-nr.second));
                cerr<<l<<' '<<l-nr.first+nr.second<<' '<<nr.first<<' '<<nr.first-l<<endl;
                root->querySum(l,l);
                root->querySum(nr.first,nr.first);
                root->rebase(nr.first,nr.first-l);
                root->rebase(l,l-(nr.first-nr.second));
                root->pupd(l,d-newH);
                valves2->upd(l,nr.second+l-nr.first);
                valves2->upd(nr.first,nr.first-l);
            } else if (prev==d){
                root->querySum(l,l);
                root->pupd(l,d-*open[l].begin());
            }
        }
        if (a==4){
            cin>>l>>r;
            cout<<(int) ((valves->query(l,r)+root->querySum(l,r))%mod+mod)%mod<<endl;
        }
        while (true){
            ll a,b,c,d;
            tie(a,b,c,d)=root->queryMax(1,n);
            if (a<0) break;
            nxt.erase(d);
            ii nr=*nxt.lower_bound(d);
            nxt.erase(nr.first);
            nr.second+=c;
            ll overflow=a*max(c,1LL)+b;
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
/*
 * soln outline:
 * maintain a segtree with x, the last pipe to be filled, and len, the length of the group
 * range update, point query
 * in the same segtree, for pipes that are unfilled, maintain ceil((valve-height)/length) and (valve-height)%length
 * for pipes that are filled, just make it inf
 * this segtree shld support RMQ and range sum
 * maintain another segtree, which stores the levels of the lowest valves, range sum, PURQ
 * on range pour, do a range subtract on all the values. for l and r,
 * do an additional operation to "pay back" the fake added water, which wld be l-(x-len+1) and x-r
 * directly operate on the node, fix it properly
 * for the pipes that overflow, check i+1 and do the direct operation again, continue until it no more overflow
 * merging operation: range update all w newX, newLen, also update the new stored values
 * open: if open higher can just ignore, else open lower update the valve segtree, and do a point pour
 * close: if close lowest pipe, break two segments apart
 */
