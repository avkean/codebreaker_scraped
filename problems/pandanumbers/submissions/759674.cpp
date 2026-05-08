/*
 Problem log:
 The approach is split the thing into first 9 bits and next 8 bits
 Then iterate from 0 to 256 to find the no of halves that &x = themselves
 min of the left half and right half sum is the answer
 
 Wow Full WA
 
 Yo after 1 day I have understand it now.
 Instead of saving it in 2 seperate arrays, why not only save it in 1 2d array.
 
 Nah fk ts, take me so much time. I didn't realise at first I can jst fix the one half
 and enumerate the other one through a 2d vector.
 
What the flying f, it's still WA. I'm gonna touch whoever make this problem

Shii lowk Ik where I were wrong but like

Nvm u precalculate one half for all the possible numbers that &x = x
 */

#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>     
using namespace std;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	ll q;
	cin>>q;
	vector<vll> a((1<<8), vll(((1<<8)), 0));
	while(q--){
		string str;
		ll n;
		cin>>str>>n;
		if(str == "add"){
			for(ll i = 0; i<256; i++){
				if((i&(n&255))==(n&255))a[n>>8][i] ++;
			}
		}
		if(str == "del"){
			for(ll i = 0; i<256; i++){
				if((i&(n&255))==(n&255))a[n>>8][i] --;
			}
		}
		if(str=="cnt"){
			ll res = 0;
			for(ll i = 0; i<256; i++){
				res += a[i][n&255]*((i&(n>>8))==i);
			}
			cout<<res<<endl;
		}
	}
	return 0;
}
                                                                  
