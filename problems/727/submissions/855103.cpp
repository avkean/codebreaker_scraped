#include <bits/stdc++.h>
using namespace std;

int main() {
    // tacothesheep luck 
	  ios::sync_with_stdio(false),cin.tie(0);
    int n;
    string s;
    cin >> n >> s;
    
    int bestl = 0;
    int bestr = 0;
    bool found = false;

    for (int i=0;i+2<n;i++) {
      if(s[i] == '7' && s[i+1] == '2' && s[i+2] == '7'){
          int l = i;
          int r = i + 2;
          while(r+2<n && s[r+1] == '2' && s[r+2] == '7'){
            r += 2;
          }
          if(r-l > bestr-bestl){
            bestl = l;
            bestr = r;
          }
          found = true;
          i = r;
      }
    }

    if(found == false){
      cout << 1 << " " << 1;
    } 
    else{
      cout << bestl + 1 << " " << bestr + 1;
    }
}