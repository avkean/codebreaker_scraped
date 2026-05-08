#include <bits/stdc++.h>

using namespace std;
#define int long long

signed main(){
 ios_base::sync_with_stdio(0);
 cin.tie(0);
 cout.tie(0);
	
 int n, k; cin>>n>>k;

 vector<int> list;
	
 for(int i=0; i<n; i++){
  int num; cin>>num;
  list.push_back(num);
 }
 
 sort(list.begin(), list.end());
	
 int left = 0;
 int right = list.size()-1;
	
 int sum;
 
 int num_pairs = 0;
	
 while (left<right){
  sum = list[left] + list[right];
  if (sum > k) {
   right--;
  }
  else {
   num_pairs += right-left;
   left++;
  }
 }
 
 cout<<num_pairs;
 
}