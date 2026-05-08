#include <bits/stdc++.h>
using namespace std;
#define int long long 


int32_t main(){
		ios_base::sync_with_stdio(false);
cin.tie(NULL);
	int	a,b,c;
	cin>>a>>b>>c;
	int arr[a][b];
	int sum=0;
	for(int i=0; i<a; i++){
		for(int j=0; j<b; j++){
		int x;
		cin>>x;
		arr[i][j]=x;
		if (i>0){
		arr[i][j]+=arr[i-1][j];
		}
		if (j>0){
		arr[i][j]+=arr[i][j-1];
			if (i>0){
				arr[i][j]-=arr[i-1][j-1];
			}
		}
		}
	}
	for (int i=0; i<a; i++){
		for(int j=0; j<b; j++){
			int highest=min(i+1,j+1);
			int lowest=-1;
			while(highest-lowest>1){
				int average=(highest+lowest)/2;
				int val=arr[i][j];
				if (i-average>=0){
					val-=arr[i-average][j];
				}
				if (j-average>=0){
					val-=arr[i][j-average];
					if (i-average>=0){
						val+=arr[i-average][j-average];
					}
				}
				if(val>=c){
					//cout<<i<<j<<endl;
					highest=average;
				}else{
					lowest=average;
				}
			}
			int val2 = arr[i][j];
			if (i-highest >= 0) val2 -= arr[i-highest][j];
			if (j-highest >= 0){
			val2 -= arr[i][j-highest];
				if (i-highest >= 0) val2 += arr[i-highest][j-highest];
			}
			if (val2 < c) continue;
				
			sum+=min(i,j)+2-highest;
			
		}
			
	}
	cout<<sum<<endl;

}