#include <bits/stdc++.h> 
using namespace std; 
const int maxn = 2e5; 
int n, a[maxn + 5]; 
bool check(int x){ 
  bool ok = true; 
  int num = 0, l = x + 1, r = n; 
  // if start in the front first
  num = a[l]; ++l; 
  while(l <= r){ 
    if(max(a[l], a[r]) < num){ 
      ok = false; 
      break; 
    } else { 
      if(min(a[l], a[r]) >= num){
        if(a[l] < a[r]){ 
          num = a[l]; 
          ++l; 
        } else { 
          num = a[r]; 
          --r; 
        }
      } else { 
        if(a[l] >= num){ 
          num = a[l]; 
          ++l; 
        } else { 
          num = a[r]; 
          --r; 
        }
      }
    }
  }
  if(ok) return true; 
  // if start in the back first
  num = 0, l = x + 1, r = n; 
  ok = true; 
  num = a[r]; --r; 
  while(l <= r){ 
    if(max(a[l], a[r]) < num){ 
      ok = false; 
      break; 
    } else { 
      if(min(a[l], a[r]) >= num){
        if(a[l] < a[r]){ 
          num = a[l]; 
          ++l; 
        } else { 
          num = a[r]; 
          --r; 
        }
      } else { 
        if(a[l] >= num){ 
          num = a[l]; 
          ++l; 
        } else { 
          num = a[r]; 
          --r; 
        }
      }
    }
  }
  if(ok) return true; 
  return false; 
}
signed main(){ 
  ios_base::sync_with_stdio(false); 
  cin.tie(0); 
  cout.tie(0); 
  
  cin >> n; 
  for(int i = 1; i <= n; ++i){ 
    cin >> a[i]; 
  }
  
  int l = 0, r = n - 1, res = 0; 
  while(l <= r){ 
    int mid = (l + r)/2; 
    if(check(mid)){ 
      r = mid - 1; 
      res = mid; 
    } else { 
      l = mid + 1; 
    }
  }
  cout << res << '\n'; 
}