#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
  
  int highway, number, capacity, travelled = 0, a, furthest = -1, possible = 0, total = 0;
  
  
  cin >> number >> highway >> capacity;
  vector<int> stations(number);
  
  for (int i = 0; i < number; i++) {
    cin >> a;
    stations[i] = a;
  }
  
  sort(stations.begin(), stations.end());
  stations.push_back(highway);
  
  for (int i = 0; i <= number; i++) {
    
    if (stations[i] > (travelled + capacity)) {
      
      if (possible == 0) {
      
        cout << "-1";
        return 0;
      
      }
      
      else {
        possible = 0;
        travelled = furthest;
        total += 1;
        
        if (stations[i] > (travelled + capacity)) {
          cout << "-1";
          return 0;
        }
            
        else {
              
          furthest = stations[i];
          possible += 1;
              
        }
            
      }
    }
    
    else {
      
      furthest = stations[i];
      possible += 1;
      
    }
    
  }
  
  
  if ((travelled + capacity) < highway) {
    cout << "-1";
  }
  else {
    cout << total;
  }
}