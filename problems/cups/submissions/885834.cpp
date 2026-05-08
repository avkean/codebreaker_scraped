#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
bool comp(vector<long long> A,vector<long long> B){
	if(A[0]!=B[0]){
		return A[0]<B[0];
	}
	else{
		return A[1]<B[1];
	}
}
int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	long long Q,X,type,extra,pos;
	vector<vector<long long>> cups,queries;
	extra=0;
	cin >> Q;
	for(int i=0;i<Q;i++){
		cin >> type >> X;
		if(type==1){
			queries.push_back({X-extra,i});
		}
		else if(type==2){
			cups.push_back({X-extra,i});
		}
		else{
			extra+=X;
		}
	}
	sort(cups.begin(),cups.end(),comp);
	for(int i=0;i<queries.size();i++){
		pos=-1;
		for(int j=131072;j>0;j/=2){
			if(pos+j<cups.size()){
				if(cups[pos+j][0]<queries[i][0]){
					pos+=j;
				}
			}
		}
		if(pos+1!=cups.size()){
			if(cups[pos+1][0]==queries[i][0]&&cups[pos+1][1]<queries[i][1]){
				cout << "YES\n";
			}
			else{
				cout << "NO\n";
			}
		}
		else{
			cout << "NO\n";
		}
	}
}