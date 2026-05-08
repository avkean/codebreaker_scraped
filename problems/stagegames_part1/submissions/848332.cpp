#include "stagegames_part1.h"
#include <bits/stdc++.h>
using namespace std;

void play1(int N) {
	int t[N];
	vector<int> res(N, 0);
	for(int i=0;i<N;i++){
		for(int j=0;j<N;j++){
			t[j]=(j+i)%N+1;
		}
		/*cout<<"ASKING ";
		for(int j=0;j<N;j++){
			cout<<t[j]<<" ";
		}
		cout<<endl;*/
		res[i]=ask1(t);
	}
	int a[N], ans[N];
	for(int i=0;i<N;i++){
		int d=res[(i+1)%N]-res[i];
		a[i]=(N-d)/2;
		ans[a[i]]=i+1;
	}
	/*cout<<"ANSWERING ";
	for(int i=0;i<N;i++){
		cout<<ans[i]<<" ";
	}
	cout<<endl;*/
	answer(ans);
}

void play2(int N) {
	
}
