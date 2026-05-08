#include <bits/stdc++.h>
using namespace std;
#define int long long
void fastscan(int &number)
{
    //variable to indicate sign of input number
    bool negative = false;
    register int c;
  
    number = 0;
  
    // extract current character from buffer
    c = getchar();
    if (c=='-')
    {
        // number is negative
        negative = true;
  
        // extract the next character from the buffer
        c = getchar();
    }
  
    // Keep on extracting characters if they are integers
    // i.e ASCII Value lies from '0'(48) to '9' (57)
    for (; (c>47 && c<58); c=getchar())
        number = number *10 + c - 48;
  
    // if scanned input has a negative sign, negate the
    // value of the input number
    if (negative)
        number *= -1;
}
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	long long m;
	fastscan(n);
	fastscan(m);
	int arr[n+1];
	for(int i=1; i<=n; i++) fastscan(arr[i]);
	vector<int> cyc;
	int v[n+1],taken[n+1];
	memset(taken,0,sizeof(taken));
	memset(v,0,sizeof(v));
	for(int i=1; i<=n; i++){
		if(v[i]) continue;
		int cur=0,x=i;
		while(!v[x]){
			cur++;
			v[x]=1;
			if(v[arr[x]]) break;
			x=arr[x];
		}
		if(cur&&!taken[cur]){
			cyc.push_back(cur);
			taken[cur]=1;
		}
	}
	assert(cyc.size()<5000);
	memset(v,0,sizeof(v));
	vector<int> primes;
	for(int i=2; i*i<=n; i++){
		if(v[i]) continue;
		primes.push_back(i);
		for(int j=i*2; j*j<=n; j+=i) v[j]=1;
	}
	
	memset(v,0,sizeof(v));
	vector<int> mults;
	for(int i=0; i<(int)cyc.size(); i++){
		for(int j=0; j<(int)primes.size(); j++){
			int num=0;
			while(cyc[i]%primes[j]==0){
				num++;
				if(v[primes[j]]<num){
					mults.push_back(primes[j]);
					v[primes[j]]++;
				}
				cyc[i]/=primes[j];
			}
		}
		if(cyc[i]!=1){
			if(v[cyc[i]]<1){
				mults.push_back(cyc[i]);
				v[cyc[i]]++;
			}
		}
	}
	long long ans=1;
	for(int i=0; i<(int)mults.size(); i++) ans=(ans*mults[i])%m;
	cout << ans;
}

