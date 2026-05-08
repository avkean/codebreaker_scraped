#include "seedflare.h"

#include <bits/stdc++.h>

using namespace std;

int query(vector<int> v){
   return SeedFlare(v);
}

vector<int> SortFlowers(int n) {
   if (n==1) return {1};
   vector<int> v;
   for (int i=1; i<=n; ++i) v.push_back(i);
   vector<int> ans;
   while ((int)v.size()){
      if ((int)v.size()==1){
         ans.push_back(v.back());
         v.pop_back();
      }else if ((int)v.size()==2){
         if (query({v[0], v[1]})) ans.push_back(v[0]), ans.push_back(v[1]);
         else ans.push_back(v[1]), ans.push_back(v[0]);
         v.clear();
      }else{
         vector<int> vv;
         vv.push_back(v[0]);
         for (int i=2; i<(int)v.size(); i+=3){
            vv.push_back(v[i]);
            vv.push_back(v[(i+1)%((int)v.size())]);
            vv.push_back(v[(i+2)%((int)v.size())]);
            vv.push_back(v[i]);
            vv.push_back(v[(i+1)%((int)v.size())]);
            vv.push_back(v[(i+2)%((int)v.size())]);
            vv.push_back(v[(i+1)%((int)v.size())]);
            vv.push_back(v[i]);
            vv.push_back(v[(i+2)%((int)v.size())]);
            vv.push_back(v[(i+1)%((int)v.size())]);
            vv.push_back(v[i]);
         }
         vv.push_back(v[1]);
         int mx=query(vv);
         if (!mx) mx=v[1];
         ans.push_back(mx);
         v.erase(find(v.begin(), v.end(), mx));
      }
   }
   reverse(ans.begin(), ans.end());
   return ans;
}