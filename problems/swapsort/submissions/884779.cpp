#include <iostream>
#include <vector>
using namespace std;
int main(){
	int N,Q,P,L,R,reverse,answer,x;
	vector<int> coins;
	reverse=0;
	answer=0;
	cin >> N >> P;
	coins.push_back(P);
	for(int i=1;i<N;i++){
		cin >> P;
		coins.push_back(P);
		if(coins[i]<coins[i-1]){
			reverse++;
		}
	}
	cin >> Q;
	for(int i=0;i<Q;i++){
		cin >> L >> R;
		L--;
		R--;
		if(L!=0){
			if(coins[L]>coins[L-1]&&coins[R]<coins[L-1]){
				reverse++;
			}
			if(coins[L]<coins[L-1]&&coins[R]>coins[L-1]){
				reverse--;
			}
		}
		if(L!=N-1){
			if(coins[L]>coins[L+1]&&coins[R]<coins[L+1]){
				reverse--;
			}
			if(coins[L]<coins[L+1]&&coins[R]>coins[L+1]){
				reverse++;
			}
		}
		if(R!=0){
			if(coins[R]>coins[R-1]&&coins[L]<coins[R-1]){
				reverse++;
			}
			if(coins[R]<coins[R-1]&&coins[L]>coins[R-1]){
				reverse--;
			}
		}
		if(R!=N-1){
			if(coins[R]>coins[R+1]&&coins[L]<coins[R+1]){
				reverse--;
			}
			if(coins[R]<coins[R+1]&&coins[L]>coins[R+1]){
				reverse++;
			}
		}
		if(L-R==1&&coins[L]>coins[R]){
			reverse++;
		}
		if(L-R==1&&coins[L]<coins[R]){
			reverse--;
		}
		if(R-L==1&&coins[L]>coins[R]){
			reverse--;
		}
		if(R-L==1&&coins[L]<coins[R]){
			reverse++;
		}
		x=coins[L];
		coins[L]=coins[R];
		coins[R]=x;
		if(reverse==0){
			answer++;
		}
	}
	cout << answer << "\n";
	for(int i=0;i<N;i++){
		cout << coins[i] << " ";
	}
}