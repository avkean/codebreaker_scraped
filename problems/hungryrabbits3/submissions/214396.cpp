#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
//const int MOD=1e9+7;
const int MOD=998244353;
const int sqn=450;
int n,arr[1000001],lol;
int brr[1000001];
bool check(int t){
	for (int i=1;i<=n;i++){
		brr[i]=arr[i];
	}
	//2 vectors left and right
	//add numbers from 1 to t into them
	int l[n+1],r[n+1];
	memset(l,0,sizeof(l));
	memset(r,0,sizeof(r));
	for (int i=1;i<=n;i++){
		//x=number of elements in left <=t-(i-1)
		//y=number of elements in right <=t-(n-i)
		//x+y>=brr[i]
		int a=max(0,t-(i-1));
		int b=max(0,t-(n-i));
		brr[i]-=min(a,b);
		if (brr[i]<=0) continue;
		if (a>b){ //i*2<n+1
			//left must have >=brr[i] elements from t-(n-i)+1 to t-(i-1)
			l[a-b]=brr[i];
		}
		else if (b>a){ //i*2>n+1
			//right must have >=brr[i] elements from t-(i-1)+1 to t-(n-i)
			r[b-a]=brr[i];
		}
		else if (brr[i]>0) return false;
	}
	if (l[0]+r[0]>0) return false;
	for (int i=1;i<=n;i++){
		l[i]=max(l[i],l[i-1]);
		r[i]=max(r[i],r[i-1]);
		if (l[i]+r[i]>i) return false;
	}
	return true;
}
void runtc(){
	cin>>n;
	for (int i=1;i<=n;i++){
		cin>>arr[i];
	}
	int mini=-1,maxi=1e9+n;
	while (mini+1<maxi){
		int mid=(mini+maxi)/2;
		if (check(mid)) maxi=mid;
		else mini=mid;
	}
	cout<<maxi;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    //freopen("meetings.in","r",stdin);
    //freopen("meetings.out","w",stdout);
    //freopen("input1.in","r",stdin);
    //freopen("output1.out","w",stdout);
    //freopen("perfectly_balanced_chapter_1_input.txt","r",stdin);
    //freopen("hackercup_output.txt","w",stdout);
    int tc;
	//cin>>tc;
    tc=1;
    for (int i=1;i<=tc;i++){
        //cout<<"Case #"<<i<<": ";
        runtc();
    }
}
