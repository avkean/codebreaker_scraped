#include <bits/stdc++.h>
using namespace std;

#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
gp_hash_table<int, int> table;

#define for0(n) for (int i = 0; i < n; ++i)
#define for0b(n) for (int i = n - 1; i >= 0; --i)

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  long long t, a, b;
  cin >> t;
  cin >> a >> b;
  if (t == 1) {
    while (a != 0 && b != 0) {
      if (a < b) swap(a, b);
      a -= b;
    }
    if (a == 1 || b == 1) {
      cout << "Yes";
    } else {
      cout << "No";
    }
  } 
  else {
	  if(a>b) swap(a,b);
	  gp_hash_table<int,int> s;
	  long long r = 1;
	  for0(b){
		  s[r]=1;
		  r=(r*a)%b;
	  }
	  gp_hash_table<int,int> ss;
	  r = 1;
	  for0(a){
		  ss[r]=1;
		  r=(r*b)%a;
	  }
	  if((s.size()==b-1 && ss.size()==a-1) || a==b | a==1){
		cout<<"Yes";
	  }
	  else{
		cout<<"No";
	  }
  }
}
