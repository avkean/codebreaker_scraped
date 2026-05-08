#include <bits/stdc++.h>
#define fi first
#define se second
#define pb push_back
using namespace std;
typedef long long ll;
typedef double dbl;
typedef pair<ll,ll> pii;
 
const int maxn = 1e5+5,MOD = 1e9+7;
ll N,Q,A[maxn],ST[26][4*maxn];
pair<bool,bool> laz[4*maxn];
//under construction

void build(int id, int l, int r){
  if( l == r){
    ST[A[l]][id] = 1;
    return;
  }
  int mid = (l+r)/2;
  build(id*2,l,mid);
  build(id*2+1,mid+1,r);
  for(int i = 0; i < 26; i++)ST[i][id] = ST[i][id*2] + ST[i][id*2+1];
  return;
}

vector<int> query(int id, int l, int r, int tarl, int tarr){
  vector<int> ret(26);
  if(laz[id].fi == 1 && l != r){
    laz[id].fi = 0;
    bool k = laz[id].se;
    int cur = 0;
    bool sec = 0;
    if(k == 1){
      for(int i = 0; i < 26; i++){
        cur += ST[i][id];
        ST[i][id*2+ sec] = ST[i][id];
        ST[i][id*2+ (!sec)] = 0;
        if(!sec && cur > (l+r)/2 - l + 1){
          ST[i][id*2+ sec] -= (cur - ( (l+r)/2 - l + 1));
          sec = 1; 
          ST[i][id*2+ sec] += (cur - ( (l+r)/2 - l + 1));
        } 
      }
    }else{
      for(int i = 25; i >= 0; i--){
        cur += ST[i][id];
        ST[i][id*2+sec] = ST[i][id];
        ST[i][id*2+ (!sec)] = 0;
        if(!sec && cur > (l+r)/2 - l + 1){
          ST[i][id*2+sec] -= (cur - ( (l+r)/2 - l + 1));
          sec = 1; 
          ST[i][id*2+sec] += (cur - ( (l+r)/2 - l + 1));
        } 
      }
    }
    laz[id*2] = laz[id*2+1] = {1,k};
  }
  for(int i = 0 ; i < 26 ; i++ ) ret[i] = 0;
  if( r < tarl || l > tarr) return ret;
  if( l >= tarl && r <= tarr){
    for(int i =0; i < 26; i++) ret[i] += ST[i][id];
    return ret;
  }
  int mid = (l+r)/2;
  vector<int> a = query(id*2,l,mid,tarl,tarr) , b = query(id*2+1,mid+1,r,tarl,tarr);
  for(int i = 0 ; i < 26; i++ ){
    ret[i] += a[i] + b[i];
  }
  return ret;
}

void update(int id, int l, int r, int tarl, int tarr, vector<int> cnt, bool k){
  if(l > tarr || r < tarl) return;
  if(l >= tarl && r <= tarr){
    int cur = 0;bool skip = 0;
    if(k == 1){
      for(int i = 0; i < 26; i++){
        cur += cnt[i];
        if(cur < l-tarl + 1 || skip){
          ST[i][id] = 0;
          continue;
        }
        ST[i][id] = cnt[i];
        if(cur - cnt[i] < l-tarl + 1) ST[i][id] -= (l-tarl+cnt[i] - cur);
        if(cur > r+1-tarl){ ST[i][id] -= (cur - (r-tarl+1)); skip=1;}
      }
    }else{
      for(int i = 25; i >= 0; i--){
        cur += cnt[i];
        if(cur < l-tarl + 1 || skip){
          ST[i][id] = 0;
          continue;
        }
        ST[i][id] = cnt[i];
        if(cur - cnt[i] < l-tarl + 1) ST[i][id] -= (l-tarl+cnt[i]- cur);
        if(cur > r-tarl+1) {ST[i][id] -= (cur - (r - tarl+1));skip=1;}
      }
    }
    if(l == r)return;
    cur = 0;
    bool sec = 0;
    if(k == 1){
      for(int i = 0; i < 26; i++){
        cur += ST[i][id];
        ST[i][id*2+sec] = ST[i][id];
        ST[i][id*2+ (!sec)] = 0;
        if(!sec && cur > (l+r)/2 - l + 1){
          ST[i][id*2+sec] -= (cur - ( (l+r)/2 - l + 1));
          sec = 1; 
          ST[i][id*2+sec] += (cur - ( (l+r)/2 - l + 1));
        } 
      }
    }else{
      for(int i = 25; i >= 0; i--){
        cur += ST[i][id];
        ST[i][id*2+ (!sec)] = 0;
        ST[i][id*2+sec] = ST[i][id];
        if(!sec && cur > (l+r)/2 - l + 1){
          ST[i][id*2+sec] -= (cur - ( (l+r)/2 - l + 1));
          sec = 1; 
          ST[i][id*2+sec] += (cur - ( (l+r)/2 - l + 1));
        } 
      }
    }
    laz[id*2] = laz[id*2+1] = {1,k};
    return;
  }
  int mid = (l+r)/2;
  update(id*2,l,mid,tarl,tarr,cnt,k);
  update(id*2+1,mid+1,r,tarl,tarr,cnt,k);
  for(int i = 0; i < 26; i++) ST[i][id] = ST[i][id*2] + ST[i][id*2+1];
  return;
}

int find(int id, int l, int r,int tar){
  if(laz[id].fi == 1 && l != r){
    laz[id].fi = 0;
    bool k = laz[id].se;
    int cur = 0;
    bool sec = 0;
    if(k == 1){
      for(int i = 0; i < 26; i++){
        cur += ST[i][id];
        ST[i][id*2+sec] = ST[i][id];
        ST[i][id*2+ (!sec)] = 0;
        if(!sec && cur > (l+r)/2 - l + 1){
          ST[i][id*2+sec] -= (cur - ( (l+r)/2 - l + 1));
          sec = 1; 
          ST[i][id*2+sec] += (cur - ( (l+r)/2 - l + 1));
        } 
      }
    }else{
      for(int i = 25; i >= 0; i--){
        cur += ST[i][id];
        ST[i][id*2+sec] = ST[i][id];
        ST[i][id*2+ (!sec)] = 0;
        if(!sec && cur > (l+r)/2 - l + 1){
          ST[i][id*2+sec] -= (cur - ( (l+r)/2 - l + 1));
          sec = 1; 
          ST[i][id*2+sec] += (cur - ( (l+r)/2 - l + 1));
        } 
      }
    }
    laz[id*2] = laz[id*2+1] = {1,k};
  }
  if(l > tar || r < tar) return 0;
  if(l >= tar && r <= tar) {
    for(int i = 0; i < 26; i++) if(ST[i][id] == 1) return i;
    return 27;
  }
  int mid = (l+r)/2;
  return find(id*2,l,mid,tar) + find(id*2+1,mid+1,r,tar);
}
 
int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  string s;
  cin >> N >> Q >> s;
  for(int i = 0; i < N; i++) A[i+1] = s[i] - 'a';
  build(1,1,N);
  while(Q--){
    int l,r,k;
    cin >> l >> r >> k;
    vector<int> cnt = query(1,1,N,l,r);
    update(1,1,N,l,r,cnt,k);
  }
  for(int i = 1; i <= N; i++){
    char c =  find(1,1,N,i)+'a';
    cout << c ;
  }
  cout << endl;
  return 0;
}