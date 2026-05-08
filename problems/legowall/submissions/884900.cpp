#include <bits/stdc++.h>
using namespace std;
#define int long long

int prime=1000000007;
int w,h;
int expo(int k, int pow){
	if(pow==0)return 1;
	if(pow==1) return k%prime;
	if(pow%2){
		int x = expo(k,(pow-1)/2);
		return (k*x%prime)*x%prime;
	}
	int x = expo(k,pow/2);
	return x*x%prime;
}
int32_t main(){
	
	cin>>w>>h;
	if(w==1){
		cout<<1;
		return 0;
	}
	//case 1: h^2 w
	if(2*w>=3*h){
	
		//precompute i choose j for all h
		int comb[h+1][h+1];
		for(int i=0;i<=h;i++){
			for(int j=0;j<=i;j++){
				if(j==0)comb[i][j]=1;
				else if(i==j){
					comb[i][j]=1;
				}
				else{
					comb[i][j]=(comb[i-1][j-1]+comb[i-1][j])%prime;
				}
			}
		}
		int dp[w+1][h+1];
		for(int i=0;i<w+1;i++){
			for(int j=0;j<h+1;j++){
				dp[i][j]=0;
			}
		}
		for(int i=1;i<w;i++){
			for(int j=1;j<=h;j++){
				if(i==1){
					dp[i][j]=comb[h][j];
					
				}
				else{
					for(int k=1; k<=h-j; k++){
						dp[i][j]+=dp[i-1][k]*comb[h-k][j];
						dp[i][j]%=prime;
					}
				}
				//cout<<"i "<< i << " j "<< j<< " "<<dp[i][j]<<endl;
			}
		}
		int ans=0;
		for(int i=1;i<=h;i++){
			ans+=dp[w-1][i];
			ans %= prime;
		}
		cout<<ans;
		return 0;
	}
	//case 2: w^2 log h(w<h)
	int fib[w+1];
	fib[1]=1;fib[2]=2;
	for(int i=3;i<=w;i++)fib[i]=(fib[i-1]+fib[i-2])%prime;
	int discon[w+1];
	fill(discon,discon+w+1,0);
	discon[1]=0;
	//precomp expo
	int expotable[w+1];
	for(int i=0;i<=w;i++){
		expotable[i]=expo(fib[i],h);
	}
	for(int i=2;i<=w;i++){
		int ct=0;
		//first violation: 1-2, 2-3, .. i-1 - i
		for(int j=1;j<i;j++){
			//first violation: j-j+1
			ct+=((expotable[j]-discon[j]))*expotable[i-j];
			ct%=prime;
			
		}
		discon[i]=ct;
		//cout<<"discon " << i << " " << discon[i] <<endl;
		
	}
	cout<<(expotable[w]-discon[w]+prime)%prime;
}
