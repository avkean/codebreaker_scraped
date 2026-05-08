// Source: https://usaco.guide/general/io


#include <bits/stdc++.h>
using namespace std;

int main(){ 
	long long n,q;
	cin>>n>>q;
	vector<long long> l(n);
	priority_queue<long long,vector<long long>,greater<long long>> pq;
	long long d=0;
	for(long long i=0;i<n;i++){
		cin>>l[i];
		pq.push(l[i]);
	}
	long long dead=0;
	for (long long i=0;i<q;i++){
		char ins;
		cin>>ins;
		if(ins == 'A'){
			long long p;
			cin >> p;
			d += p;
			while(!pq.empty() and pq.top()<=d){
				pq.pop();
				dead++;
			} 
		}
		else{
			long long d;
			cin>>d;
			if (pq.empty()){

			}
			else{
				long long smallesthealth=pq.top();
				pq.pop();
				pq.push(smallesthealth + d);
			}
		}
	}
	cout<<dead;
}
