#include <bits/stdc++.h>
using namespace std;
#define ii pair<int,int>
#define iii pair<ii,int>
#define ll long long
#define LL pair<ll,ll>

const int INF=1e9;

ii lca(int s,int e,int l,int r,int pos){ //find lca of 2 nodes
    int m=s+e>>1;
    if (r<=m && m<pos) return ii(s,e);
    else if (pos<=m && m<l) return ii(s,e);
    if (pos<=m) return lca(s,m,l,r,pos);
    else return lca(m+1,e,l,r,pos);
}


struct node{
	int s,e,m;
	LL fw=LL(0,0),bw=LL(0,0);
	node *l=nullptr, *r=nullptr;
	
	node (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
	}
	
	inline bool inside(int i){
		return s<=i && i<=e;
	}
	
	inline LL add(LL i,LL j){
		return LL(i.first+j.first,i.second+j.second);
	}
	
	void update(int i, bool j){
        if (s==e){
			if (j){
				fw=add(fw,LL(s,1));
				bw=add(bw,LL(-s,1));
			}
			else{
				fw=add(fw,LL(-s,-1));
				bw=add(bw,LL(s,-1));
			}
		}
        else{
            if (i<=m){
                if (l==nullptr) l=new node(i,i);
                else if (!l->inside(i)){
                    node *temp=l;
                    ii child=lca(s,e,l->s,l->e,i);
                    l=new node(child.first,child.second);
                    if (temp->e<=l->m) l->l=temp;
                    else l->r=temp;
                }
                l->update(i,j);
            }
            else{
                if (r==nullptr) r=new node(i,i);
                else if (!r->inside(i)){
                    node *temp=r;
                    ii child=lca(s,e,r->s,r->e,i);
                    r=new node(child.first,child.second);
                    if (temp->e<=r->m) r->l=temp;
                    else r->r=temp;
                }
                r->update(i,j);
            }
            
            fw=add((l==nullptr)?LL(0,0):l->fw,(r==nullptr)?LL(0,0):r->fw);
            bw=add((l==nullptr)?LL(0,0):l->bw,(r==nullptr)?LL(0,0):r->bw);
        }
    }
	
	LL fquery(int i,int j){
		if (i<=s && e<=j) return fw;
		else{
			if (j<=m) return (l==nullptr)?LL(0,0):l->fquery(i,j);
			else if (m<i) return (r==nullptr)?LL(0,0):r->fquery(i,j);
			else return add((l==nullptr)?LL(0,0):l->fquery(i,m),(r==nullptr)?LL(0,0):r->fquery(m+1,j));
		}
	}
	
	LL bquery(int i,int j){
		if (i<=s && e<=j) return bw;
		else{
			if (j<=m) return (l==nullptr)?LL(0,0):l->bquery(i,j);
			else if (m<i) return (r==nullptr)?LL(0,0):r->bquery(i,j);
			else return add((l==nullptr)?LL(0,0):l->bquery(i,m),(r==nullptr)?LL(0,0):r->bquery(m+1,j));
		}
	}
}*root=new node(1,INF);

int n,k,q;
set<iii> s; 

inline auto ins(iii i){
	//printf("inserting: %d %d %d\n",i.first.first,i.first.second,i.second);
	root->update(i.first.second,true);
	return s.insert(i).first;
}

inline void del(iii i){
	//printf("deleting: %d %d %d\n",i.first.first,i.first.second,i.second);
	root->update(i.first.second,false);
	s.erase(i);
}

int main(){
	//freopen("input.txt","r",stdin);
	
	scanf("%d%d%d",&n,&k,&q);
	
	ins(iii(ii(1,n),1));

	int a,b,c;
	while (q--){
		scanf("%d",&a);
		
		if (a==1){
			scanf("%d%d",&a,&b);
			
			ll res=(b-a)*2LL+abs(k-a)+abs(k-b)+1;
			
			LL temp;
			
			if (a<=min(b-1,k-1)){
				temp=root->bquery(a,min(b-1,k-1));
				//printf("back: %lld %lld\n",temp.first,temp.second);
				res+=(temp.first+temp.second*k-temp.second)*2;
			}
			if (max(a,k+1)<=b-1){
				temp=root->fquery(max(a,k+1),b-1);
				//printf("front: %lld %lld\n",temp.first,temp.second);
				res+=(temp.first-temp.second*k)*2;
			}
			
			printf("%lld\n",res);
		}
		else if (a==2){
			scanf("%d%d%d",&a,&b,&c);
			
			auto it=--s.upper_bound(iii(ii(a,INF),INF));
			
			if ((*it).first.first<=a && b<=(*it).first.second){ ///contained in another
				if ((*it).first.first<a){
					ins(iii( ii((*it).first.first,a-1) , (*it).second) );
				}
				if (b<(*it).first.second){
					ins(iii( ii(b+1,(*it).first.second) , (*it).second) );
				}
				del(*it);
			}
			else{
				if ((*it).first.first<a){
					ins(iii( ii((*it).first.first,a-1) , (*it).second) );
				}
				it++;
				del(*prev(it));
				
				while (it!=s.end() && (*it).first.second<b){
					it++;
					del(*prev(it));
				}
				
				if (b<(*it).first.second){
					ins(iii( ii(b+1,(*it).first.second) , (*it).second) );
				}
				del(*it);
			}
			
			it=ins(iii(ii(a,b),c));
			
			iii temp;
			if (it!=s.begin() && (*prev(it)).second==(*it).second){
				it=prev(it);
				temp=iii( ii((*it).first.first,(*next(it)).first.second) , (*it).second);
				del(*next(it));
				del(*it);
				it=ins(temp);
			}
			if (next(it)!=s.end() && (*it).second==(*next(it)).second){
				temp=iii( ii((*it).first.first,(*next(it)).first.second) , (*it).second);
				del(*next(it));
				del(*it);
				ins(temp);
			}
		}
		else{
			scanf("%d",&a);
			k=a;
		}
		
		/*
		for (auto &it:s){
			printf("%d %d %d\n",it.first.first,it.first.second,it.second);
		}
		printf("\n");
		//*/
	}
}