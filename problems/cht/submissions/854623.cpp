#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef vector<ll> vll;
typedef pair<ll,ll> pll;
#define placeholder (make_pair(0ll,-numeric_limits<long long>::max()))


struct Vertex {
    ll left, right;
    pll val = placeholder;
    Vertex *left_child = nullptr, *right_child = nullptr;

    Vertex(ll lb, ll rb) {
        left = lb;
        right = rb;
    }

    void extend() {
        if (!left_child && left + 1 < right) {
            ll m = (left + right) / 2;
            left_child = new Vertex(left, m);
            right_child = new Vertex(m, right);
        }
    }

    void insert(pll line) {
      if (line.first*right+line.second < val.first*right+val.second) swap(val, line);
      if (right - left == 1) return;
      if (left_child == nullptr) extend();
      ll m = (left+right)/2;
      if (line.first*m+line.second < val.first*m+val.second){right_child->insert(line); return;}
      swap(val, line);
      left_child->insert(line);
    }

    ll query(ll x) {
        ll cur = val.first*x+val.second;
        if (right - left == 1 || left_child == nullptr) return cur;
        ll m = (left+right)/2;
        if (x < m) return max(left_child->query(x), cur);
        return max(right_child->query(x), cur);
    }
};

int main(){
  ll N; cin >> N;
  vll A(N,0), B(N,0);
  ll maxN = 0;
  for (ll i = 0; i < N; ++i){
    cin >> A[i];
  }
  for (ll i = 0; i < N; ++i){
    cin >> B[i];
    maxN = max(maxN, B[i]);
  }
  
  Vertex LCT(0,maxN);
  ll F = 0;
  
  
  for (ll i = 0; i < N; ++i){
    F = max(F, LCT.query(B[i]));
    LCT.insert(make_pair(A[i],F));
  }
  
  cout << F << endl;
  
  return 0;
}