#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
    ll n;
    cin >> n;
    
    unordered_set <ll> deleted;
    
    stack <ll> duilie;
    
    while (n--){
      ll op;
      cin >> op;
      
      if (op == 1){
        ll i;
        cin >> i;
        duilie.push(i);
        if (deleted.count(i)) deleted.erase(i);
      }
      
      else if (op == 2){
        ll i;
        cin >> i;
        deleted.insert(i);
      }
      
      else if (op == 3){
        //delete all invalid conversations
        while (deleted.count(duilie.top())) duilie.pop();
        duilie.pop();
      }
      
      else{
        while (!duilie.empty() && deleted.count(duilie.top())) duilie.pop();
        if (!duilie.empty()) cout << duilie.top() << "\n";
        else cout << -1 << "\n";
      }
    }
}