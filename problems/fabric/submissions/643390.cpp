#include <bits/stdc++.h>
using namespace std;

int N,M;
int K;
int lst[2100][2100];
int l[2100];
int parent[2100];
int sise[2100];
int pq[2100];

int root(int i){
	if(parent[i] == i) return i;
	return parent[i] = root(parent[i]);	
}

int main(){
	
	scanf(" %d",&N);
	scanf(" %d",&M);
	scanf(" %d",&K);
	
	for(int i = 0; i < N; i++){
		for(int j = 0; j < M; j++) scanf(" %d",&lst[i][j]);
	}
	
	for(int i = 0; i < M; i++) l[i] = 0;
	
	long long int ans = 0;
	
	for(int i = 0; i < N; i++){
		for(int j = 0; j < M; j++){
			if(lst[i][j] == 1) l[j] = 0;
			else l[j]++;
		}
		
		vector<pair<int,int>> v;
		
		for(int j = 0; j < M; j++) parent[j] = -1;
		for(int j = 0; j < M; j++) sise[j] = 1;
		for(int j = 0; j < M; j++) v.push_back({l[j],j});
		for(int j = 0; j <= M; j++) pq[j] = 0;

		sort(v.begin(),v.end(),greater<pair<int,int>>());
		
		int seg = 0;
		long long int k = 0;
		long long int incre = 0;
		
		int it = 0;
		int need = 1;
		
		for(int i = N; i >= 1; i--){
			while(need * i < K && need != M + 1){
				k -= pq[need];
				incre -= pq[need];
				seg -= pq[need];
				incre -= k;
				k -= seg;
				need++;
			}

			while(it != v.size() && v[it].first == i){
				int j = v[it].second;
				it++;
				
				int num = sise[j];
				parent[j] = j;
				
				if(j != 0 && parent[j - 1] != -1){
					int h = root(j-1);
					num += sise[h];
					if(sise[h] >= need){
						pq[sise[h]]--;
						seg -= 1;
						k -= sise[h] - need + 1;
						incre -= (sise[h] - need + 1) * (sise[h] - need + 2) / 2;
					}
					parent[h] = j;
				}
				if(j != M - 1 && parent[j + 1] != -1){
					int h = root(j+1);
					num += sise[h];
					if(sise[h] >= need){
						pq[sise[h]]--;
						seg -= 1;
						k -= sise[h] - need + 1;
						incre -= (sise[h] - need + 1) * (sise[h] - need + 2) / 2;
					}
					parent[h] = j;
				}
				sise[j] = num;
				//printf("%d %d\n",sise[j],j);
				if(sise[j] >= need){
					pq[sise[j]]++;
					seg += 1;
					k += sise[j] - need + 1;
					incre += (sise[j] - need + 1) * (sise[j] - need + 2) / 2;
				}
			}
			//printf("%d %d %lld %lld %d\n",i,seg,k,incre,need);
			ans += incre;
		}
	}
	
	printf("%lld",ans);
}
