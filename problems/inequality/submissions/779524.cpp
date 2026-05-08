#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 5e5+5;
struct node{
  node *l = nullptr, *r = nullptr;
  ll s, e, m;
  ll val, cval, tval, lazy;
  node(ll _s, ll _e){
      s = _s;
      e = _e;
      m = (s+e)/2;
      lazy = -1;
      val = 0;
      cval = 0;
      tval = 0;
  }
  void create(){
      if (s != e){
          if (l == nullptr){
              l = new node(s, m);
              r = new node(m+1, e);
          }
      }
  }
void prop(){
      if (lazy == -1) return;
      val = lazy;
      tval = val*cval;
      if (s != e){
          create();
          l->lazy = lazy;
          r->lazy = lazy;
      }
      lazy = -1;
  }
   ll query(ll qs){
      create();
      prop();
      if (s==e) return val;
      if (qs <= m) return l->query(qs);
      if (qs > m) return r->query(qs);
  }
  void update(ll qs, ll qe, ll k){
      create();
      prop();
      if (qs <= s && e <= qe){
          lazy = k;
          prop();
          return;
        }
      if (qe <= m) l->update(qs, qe, k);
      else if (qs > m) r->update(qs, qe, k);
      else{
          l->update(qs, m, k);
          r->update(m+1, qe, k);
      }
      l->prop(); r->prop();
      tval = l->tval+r->tval;
  }
  void cupdate(ll qs,ll k){
      create();
      prop();
      if (s==e){
        cval = k;
        tval = val*cval;
        return;
      }
      if (qs <= m) l->cupdate(qs, k);
      else if (qs > m) r->cupdate(qs,k);
      l->prop(); r->prop();
      cval = l->cval+r->cval;
      tval = l->tval+r->tval;
  }
  ll cquery(ll qs, ll qe){
      create();
      prop();
      if (qs <= s && e <= qe) return cval;
      if (qe <= m) return l->cquery(qs, qe);
      if (qs > m) return r->cquery(qs, qe);
      return l->cquery(qs, m) + r->cquery(m+1, qe);
  }
  ll tquery(ll qs, ll qe){
      create();
      prop();
      if (qs <= s && e <= qe) return tval;
      if (qe <= m) return l->tquery(qs, qe);
      if (qs > m) return r->tquery(qs, qe);
      return l->tquery(qs, m) + r->tquery(m+1, qe);
  }
}*seggs;


ll N,a[maxn],b[maxn];
ll l[maxn],r[maxn];
ll l2[maxn],r2[maxn];
ll l3[maxn],r3[maxn];
stack<ll> mono;
deque<pair<ll,ll>> mono2;
priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> pq;
ll ans[maxn];
vector<ll> lstart[maxn];

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++) cin >> a[i];
    for(int i=1;i<=N;i++) cin >> b[i]; 

    for(int i=1;i<=N;i++) b[i] = a[i]+b[i];

    mono.push(0);
    for(int i=1;i<=N;i++){
        while(mono.top()!=0 && a[mono.top()]<a[i]) mono.pop();
        l[i] = mono.top();
        mono.push(i);
    }
    while(!mono.empty()) mono.pop();
    mono.push(N+1);
    for(int i=N;i>0;i--){
        while(mono.top()!=N+1 && a[mono.top()]<a[i]) mono.pop();
        r[i] = mono.top();
        mono.push(i);
    }
    while(!mono.empty()) mono.pop();
    mono.push(0);
    for(int i=1;i<=N;i++){
        while(mono.top()!=0 && b[mono.top()]<b[i]) mono.pop();
        l2[i] = mono.top();
        mono.push(i);
    }
    mono2.push_front({LLONG_MAX,N+1});
    for(int i=N;i>0;i--){
        while(mono2.front().first < a[i]) mono2.pop_front();
        r2[i] = lower_bound(mono2.begin(),mono2.end(),pair<ll,ll>(b[i],67))->second;
        mono2.push_front({a[i],i});
    }
    while(!mono.empty()) mono.pop();
    mono.push(N+1);
    for(int i=N;i>0;i--){
        while(mono.top()!=N+1 && b[mono.top()]<b[i]) mono.pop();
        r3[i] = mono.top();
        mono.push(i);
    }
    mono.push(0);
    for(int i=1;i<=N;i++){
        while(mono.top()!=0 && b[mono.top()]<a[i]) mono.pop();
        l3[i] = mono.top();
        while(mono.top()!=0 && b[mono.top()]<b[i]) mono.pop();
        mono.push(i);
    }

    ll cur = 0;
    for(int i=1;i<=N;i++) cur += (i-l[i])*(r[i]-i)*a[i];
    cout << cur << '\n';

    for(int i=1;i<=N;i++) lstart[l[i]].push_back(i);
    seggs = new node(0,4e6+5);

    for(int i=1;i<=N;i++){
        cur -= (i-l3[i])*(r[i]-i)*a[i];
        cur += (i-l2[i])*(r2[i]-i)*b[i];
        pq.push({r3[i],i});

        while(!pq.empty() && pq.top().first<=i){
            ll j = pq.top().second;
            pq.pop();
            cur -= (j-l2[j])*(r2[j]-j)*b[j];
            cur += (j-l2[j])*(r3[j]-j)*b[j];
        }

        for(ll j:lstart[i-1]){
            seggs->update(a[j],a[j],i-1);
            seggs->cupdate(a[j],(r[j]-j)*a[j]);
        }
        seggs->cupdate(a[i],0);
        ll sm = 0;
        cur += seggs->tquery(0,b[i]-1);
        cur -= i*seggs->cquery(0,b[i]-1);

        seggs->update(0,b[i]-1,i);

        cout << cur << '\n';
    }

}