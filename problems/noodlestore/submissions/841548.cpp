#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	ll q;
	cin >> q;
	
	queue <ll> ppl; //stores ids
	
  unordered_set <ll> runout;
  
  unordered_map <ll, ll> tLimit, typeNoodle; //maps ids to (limit for t, noodle type)
  
  for (ll t = 1; t <= q; ++t){
    ll op;
    cin >> op;
    if (op == 1){
      ll c, t, f;
      cin >> c >> t >> f;
      
      ppl.push(c);
      tLimit[c] = t;
      typeNoodle[c] = f;
		
	  //while (!ppl.empty() && tLimit[ppl.front()] <= t) ppl.pop();
    }
    else if (op == 2){
      ll c, f;
      cin >> c >> f;
      typeNoodle[c] = f;
	  //while (!ppl.empty() && tLimit[ppl.front()] <= t) ppl.pop();
    }
    else if (op == 3){
      ll f;
      cin >> f;
      runout.insert(f);
	  //while (!ppl.empty() && tLimit[ppl.front()] <= t) ppl.pop();
    }
    else{
      //firstly we pop invalid ppl from the queue
      while ((!ppl.empty() && tLimit[ppl.front()] < t) || (!ppl.empty() && runout.count(typeNoodle[ppl.front()]))) ppl.pop();
      //if not then we serve the person who is at the front
      if (ppl.empty()) cout << -1 << "\n";
      else{
        cout << ppl.front() << "\n";
        ppl.pop();
      }
    }
  }
}