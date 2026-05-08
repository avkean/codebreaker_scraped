#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ii pair<ll,ll>

ll n,k;
ii pos[200005];
vector<ll> hor,ver;
deque<ii> h,v;

ll ans;

void print_ans(){
	printf("DEBUG:\n");
	printf("%lld\n",ans);
	for (auto &it:h) printf("%lld-%lld ",it.first,it.second);
	printf("\n");
	for (auto &it:v) printf("%lld-%lld ",it.first,it.second);
	printf("\n\n");
}
int main(){
	//freopen("input.txt","r",stdin);
	scanf("%lld%lld",&n,&k);
	
	for (int x=0;x<n;x++){
		scanf("%lld%lld",&pos[x].first,&pos[x].second);
		
		hor.push_back(pos[x].first);
		ver.push_back(pos[x].second);
	}
	
	sort(hor.begin(),hor.end());
	sort(ver.begin(),ver.end());
	
	for (int x=0;x<n;x++) ans+=(2*x-n+1)*(hor[x]+ver[x]);

	
	for (auto &it:hor){
		if (h.empty() || h.back().first!=it) h.push_back(ii(it,1));
		else h.back().second++;
	}
	
	for (auto &it:ver){
		if (v.empty() || v.back().first!=it) v.push_back(ii(it,1));
		else v.back().second++;
	}
	
	//print_ans();
	
	int choice,best;
	while (k>0 && (h.size()>1 || v.size()>1)){
		best=1000000000,choice=-1;
		
		if (h.front().second<best){
			choice=0;
			best=h.front().second;
		}
		if (h.back().second<best){
			choice=1;
			best=h.back().second;
		}
		if (v.front().second<best){
			choice=2;
			best=v.front().second;
		}
		if (v.back().second<best){
			choice=3;
			best=v.back().second;
		}
		
		ll relax;
		//cout<<"choice: "<<choice<<endl;
		switch (choice) {
			case 0:
				relax=(h[1].first-h[0].first)*(h[0].second);
				if (k>=relax){
					ans-=(h[1].first-h[0].first)*(n-h[0].second)*(h[0].second);
					h[1].second+=h[0].second;
					h.pop_front();
					k-=relax;
				}
				else{
					relax=k/h[0].second;
					ans-=(relax)*(n-h[0].second)*(h[0].second);
					h[0].first+=relax;
					k-=relax*h[0].second;
					if (k && h[1].first!=h[0].first+1){
						ii temp=h.front();
						h.pop_front();
						h.push_front(ii(temp.first+1,0));
						h.push_front(temp);
					}
					while (k--){
						h[0].second--;
						h[1].second++;
						ans-=n-h[0].second*2-1;
					}
				}
				break;
			
			case 1:
				relax=(h[h.size()-1].first-h[h.size()-2].first)*(h[h.size()-1].second);
				if (k>=relax){
					ans-=(h[h.size()-1].first-h[h.size()-2].first)*(n-h[h.size()-1].second)*(h[h.size()-1].second);
					h[h.size()-2].second+=h[h.size()-1].second;
					h.pop_back();
					k-=relax;
				}
				else{
					relax=k/h[h.size()-1].second;
					ans-=(relax)*(n-h[h.size()-1].second)*(h[h.size()-1].second);
					h[h.size()-1].first-=relax;
					k-=relax*h[h.size()-1].second;
					if (k && h[h.size()-2].first!=h[h.size()-1].first-1){
						ii temp=h.back();
						h.pop_back();
						h.push_back(ii(temp.first-1,0));
						h.push_back(temp);
					}
					while (k--){
						h[h.size()-1].second--;
						h[h.size()-2].second++;
						ans-=n-h[h.size()-1].second*2-1;
					}
				}
				break;
			
			case 2:
				relax=(v[1].first-v[0].first)*(v[0].second);
				if (k>=relax){
					ans-=(v[1].first-v[0].first)*(n-v[0].second)*(v[0].second);
					v[1].second+=v[0].second;
					v.pop_front();
					k-=relax;
				}
				else{
					relax=k/v[0].second;
					ans-=(relax)*(n-v[0].second)*(v[0].second);
					v[0].first+=relax;
					k-=relax*v[0].second;
					if (k && v[1].first!=v[0].first+1){
						ii temp=v.front();
						v.pop_front();
						v.push_front(ii(temp.first+1,0));
						v.push_front(temp);
					}
					while (k--){
						v[0].second--;
						v[1].second++;
						ans-=n-v[0].second*2-1;
					}
				}
				break;
			
			case 3:
				relax=(v[v.size()-1].first-v[v.size()-2].first)*(v[v.size()-1].second);
				if (k>=relax){
					ans-=(v[v.size()-1].first-v[v.size()-2].first)*(n-v[v.size()-1].second)*(v[v.size()-1].second);
					v[v.size()-2].second+=v[v.size()-1].second;
					v.pop_back();
					k-=relax;
				}
				else{
					relax=k/v[v.size()-1].second;
					ans-=(relax)*(n-v[v.size()-1].second)*(v[v.size()-1].second);
					v[v.size()-1].first-=relax;
					k-=relax*v[v.size()-1].second;
					if (k && v[v.size()-2].first!=v[v.size()-1].first-1){
						ii temp=v.back();
						v.pop_back();
						v.push_back(ii(temp.first-1,0));
						v.push_back(temp);
					}
					while (k--){
						v[v.size()-1].second--;
						v[v.size()-2].second++;
						ans-=n-v[v.size()-1].second*2-1;
					}
				}
				break;
		}
		
		//print_ans();
	}
	
	printf("%lld\n",ans);
	for (int x=0;x<n;x++){
		if (pos[x].first<=h.front().first){
			printf("%lld ",h.front().first);
			h.front().second--;
			if (!h.front().second) h.pop_front();
		}
		else if (h.back().first<=pos[x].first){
			printf("%lld ",h.back().first);
			h.back().second--;
			if (!h.back().second) h.pop_back();
		}
		else printf("%lld ",pos[x].first);
		
		if (pos[x].second<=v.front().first){
			printf("%lld\n",v.front().first);
			v.front().second--;
			if (!v.front().second) v.pop_front();
		}
		else if (v.back().first<=pos[x].second){
			printf("%lld\n",v.back().first);
			v.back().second--;
			if (!v.back().second) v.pop_back();
		}
		else printf("%lld\n",pos[x].second);
	}
}