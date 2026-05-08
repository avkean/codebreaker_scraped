#include "circuit.h"
#include <bits/stdc++.h>
#define int long long 
using namespace std;
#define debug(x) if(0) cout << #x << " is " << x << endl;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
const int MOD = 1000002022;
int vals[200005];
int N, M;
int expo(int a, int b){
	int ans = 1;
	while(b > 0){
		if(b % 2) ans *= a;
		a *= a;
		a %= MOD;
		ans %= MOD;
    	b /= 2;
	}
	return ans;
}
int inv(int a){
  return expo(a, 497758631); 
}
struct guy{
	int x, y, z;
	//2^x * 223^y * z
	guy(int X, int Y, int Z){
		x = X;
		y = Y;
		z = Z % MOD;
	}
	int eval(){
		return (((expo(2, x) * expo(223, y)) % MOD) * z) % MOD;
	}
};
guy* divide(guy* A, guy* B){
  int newX = A->x - B->x;
  int newY = A->y - B->y;
  int newZ = (A->z * inv(B->z)) % MOD;
  return new guy(newX, newY, newZ);
}
guy* mul(guy* A, guy* B){
  int newX = A->x + B->x;
  int newY = A->y + B->y;
  int newZ = (A->z * B->z) % MOD;
  return new guy(newX, newY, newZ);
}
guy* convert(int A){
  int x = 0;
  while(A % 2 == 0){
    x++;
    A /= 2;
  }
  int y = 0;
  while(A % 223 == 0){
    y++;
    A /= 223;
  }
  return new guy(x, y, A);
}
struct node{
  int S, E, M, sumAll, sumOnes, lazy;
  node *l, *r;
  node(int s, int e){
    S = s;
    E = e;
    M = (S + E) >> 1;
    lazy = 0;
    if(S == E){
      sumAll = vals[S];
      sumOnes = 0;
      return;
    }
    l = new node(S, M);
    r = new node(M + 1, E);
    sumAll = l->sumAll + r->sumAll;
    sumOnes = l->sumOnes + r->sumOnes;
  }
  void prop(){
    if(S == E) return;
    if(lazy != 0){
      l->lazy ^= lazy;
      r->lazy ^= lazy;
      l->sumOnes = l->sumAll - l->sumOnes;
      r->sumOnes = r->sumAll - r->sumOnes;
      lazy = 0;
    }
  }
  void upd(int s, int e){
    if(s > e) return;
    prop();
    if(s == S && e == E){
      lazy ^= 1;
      sumOnes = sumAll - sumOnes;
      return;
    }
    if(e <= M) l->upd(s, e);
    else if(s > M) r->upd(s, e);
    else{
      l->upd(s, M);
      r->upd(M + 1, e);
    }
    sumOnes = l->sumOnes + r->sumOnes;
  }
}*seggs;
void init(int32_t n, int32_t m, vector<int32_t> P, vector<int32_t> A) {
  N = n;
  M = m;
  debug('star')
  int children[N + M];
  for(int i=0;i<N+M+5;i++) vals[i] = 0;
  memset(children, 0, sizeof(children));
  for(int i=1;i<N+M;i++){
    children[P[i]]++;
  }
  guy* arr[N + M];
  arr[0] = convert(max(1LL, children[0]));
  guy* tot = convert(max(1LL, children[0]));
  for(int i=1;i<N+M;i++){
    guy* x = convert(max(1LL, children[i]));
    arr[i] = mul(arr[P[i]], x);
    tot = mul(tot, x);
  }
  debug('stupid')
  for(int i=0;i<N+M+5;i++){
    vals[i] = 0;
    debug(i);
  }
  for(int i=0;i<N+M;i++){
    debug(i)
    vals[i] = divide(tot, arr[i])->eval();
  }
  debug('vas')
  seggs = new node(0, N + M);
  for(int i=0;i<M;i++){
    if(A[i]) seggs->upd(N + i, N + i);
  }
  debug('init')
}

int32_t count_ways(int32_t L, int32_t R) {
  seggs->upd(L, R);
  return seggs->sumOnes % MOD;
}
