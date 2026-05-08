#include <bits/stdc++.h>
#include "secret.h"
using namespace std;

int st[11][1001];

void Init(int N, int A[]){
	for(int i=0;i<N;i++)st[0][i]=A[i];
	int maxk=log2(N)+1;
	for(int k=1;k<maxk;k++){
		int blocksize=1<<(k+1);
		for(int i=0;i<N;i+=blocksize){
			int mid=min(i+(1<<k)-1,N-1);
			int end=min(i+blocksize-1,N-1);
			st[k][mid]=st[0][mid];
			for(int j=mid-1;j>=i;j--)st[k][j]=Secret(st[0][j],st[k][j+1]);
			if(mid+1<N){
				st[k][mid+1]=st[0][mid+1];
				for(int j=mid+2;j<=end;j++)st[k][j]=Secret(st[k][j-1],st[0][j]);
			}
		}
	}
}
	

int Query(int L, int R){
	if(L==R)return st[0][L];
	int k=log2(L^R);
	return Secret(st[k][L],st[k][R]);
}