#include <bits/stdc++.h>
using namespace std;
#define int long long 

struct ball{
  int mid,l,r;
};
struct skibidi{
  priority_queue<int> low;
  priority_queue<int,vector<int>,greater<int>> high;
  int mid = -1;
  int val = 0;
  //high should always = or +1 elements more than low
  //mid should always be high.top()
  void update(int a){
    //cerr<<"before update "<<a<<" val: "<<val<<endl;
    if(low.empty() || a >= low.top()){
      if(!high.empty()) val += abs(a - mid);
      high.push(a);
    } else{
      low.push(a);
      if(!high.empty()) val += abs(mid - a);
    }
    //balance sides
    if(high.size() > low.size()+1){
      int t = high.top();
      int diff = high.size() - low.size() - 2;
      //if logic right then i shd nvr have to use the diff variable
      //cos only possible diff if my balancing is right every time is 2 
      //rebase of mid 

      high.pop();
      low.push(t);
      
    }
    else if(low.size() > high.size()){
      if(high.size() == 0){
        int t = low.top();
        low.pop();
        high.push(t);
      } else{
      int t = low.top();
      int curmid = high.top();
      //max diff is 1, so it shd be the diff add to val
      low.pop();
      high.push(t);
      val -= curmid - t;
      }
    } else {
      int t = high.top();
      if(t < mid){
        //new element added in high thats smaller than cur mid
        int diff = mid - t;
        val -= diff * (high.size()-1 - low.size()+1); //shd be diff*1 
        assert(high.size() - low.size() == 1);
        
      }
    }
    mid = high.top();
    //cerr<<"after update "<<a<<" val: "<<val<<endl;

  }
  

};

int32_t main() 
{   ios_base::sync_with_stdio(0);cin.tie(0);
    int k,n; cin>>k>>n;
    if(k == 1){
      vector<int> v;
      v.reserve(2*n);
      int ans = 0;
      for(int x = 0;x < n; ++x){
        int a,b; char c,d;
        cin>>c>>a>>d>>b;
        
        if(c == d){
          ans += abs(a-b);
        }
        else{
          v.push_back(a);
          v.push_back(b);
        }
      }
      sort(v.begin(),v.end());
      n = v.size();
      int tar = v[n/2];
      for(auto& c : v) ans += abs(c-tar);
      cout<<ans+n/2;      
      return 0;
    }
    
    vector<ball> v;
    v.reserve(n);
    int ans = 0;
    for(int x = 0;x < n; ++x){
      int a,b; char c,d;
      cin>>c>>a>>d>>b;
      
      if(c == d){
        ans += abs(a-b);
      }
      else{
        v.push_back({(a+b), a, b}); 
      }
    }
    n = v.size();
    sort(v.begin(),v.end(),[&](ball& a, ball& b){return a.mid < b.mid;});
    for(auto& b : v){
      //cerr<<"ball "<<b.l<<' '<<b.r<<endl;
    }
    skibidi ll,rr;
    vector<int> lv(n+1),rv(n+1);
    
    for(int x = 0; x < n; ++x){
      ll.update(v[x].l);
      ll.update(v[x].r);
      lv[x+1] = ll.val;
    }
    for(int x = 0; x<n;++x){

      rr.update(v[n-x-1].l);
      rr.update(v[n-x-1].r);
      rv[n-x-1] = rr.val;

      }
    int ansmin = 1e18;
    for(int x = 0; x <= n; ++x){
      ansmin = min(ansmin, lv[x]+rv[x]);
      //cerr<<lv[x]<<' '<<rv[x]<<endl;
    }
    cout<<ans+ansmin+n;
    
    
    
    
    
    return 0;
}