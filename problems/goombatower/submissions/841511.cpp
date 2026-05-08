#include <iostream>
#include <climits>
using namespace std;
#define ll long long

struct node{
	ll s, e, m;
	ll val;

	node* left = nullptr;
	node* right = nullptr;

	node(ll _s, ll _e){
		s = _s; e = _e; m = (s+e)/2;
		left = right = nullptr;
		if (s == e) val = 1;
		else val = e-s+1;
		//val = left->val + right->val;
	}
	
	void createNode(){
	  if (left == nullptr){
	    left = new node(s, m);
		right = new node(m+1, e);
		val = left->val + right->val;
	  }
	}

	void update(ll num, ll v){
		if (s == e){
			//leaf node
			val = v;
			return;
		}
		createNode();
		if (num <= m) left->update(num, v);
		else right->update(num, v);
		val = left->val + right->val;
	}

	ll bsta(ll target){
		//binary search for smallest prefix with sum ≥ target
		//sum is always monotonically increasing
		//cout << "We are at goombas " << s << " to " << e << "\n";
		if (s == e){
		  //cout << "Leaf Node\n";
			if (val >= target){
			  //cout << "Yes the answer is goomba " << s << "\n";
			  return s;
			}
			else return -1;
		}
		createNode();
		//cout << "In the left segment from " << left->s << " to " << left->e << ", there are ";
		//cout << left->val << " goombas\n";
		//cout << "In the right segment from " << right->s << " to " << right->e << ", there are ";
		//cout << right->val << " goombas\n";
		if (left->val >= target){
		  //cout << "Left side fits requirements, bsta to left\n";
		  return left->bsta(target);
		}
		else if (right->val >= target - left->val){
		  //cout << "Right side fits requirements, bsta to right\n";
		  return right->bsta(target - left->val);
		}
		else return -1;
	}
};

int main(){
	ll n, m;
	cin >> n >> m;

	node* root = new node(1, n);

	while (m--){
		char op;
		cin >> op;

		if (op == 'D'){
			ll x;
			cin >> x;
			ll idx = root->bsta(x);
			root->update(idx, 0);
		}

		else{
			ll y;
			cin >> y;
			cout << root->bsta(y) << "\n";
		}
	}
}