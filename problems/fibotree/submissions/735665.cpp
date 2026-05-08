#include <bits/stdc++.h>
using namespace std;

const long long M = 998244353;

long long id[2][2] = {{1, 0}, {0, 1}};
long long zero[2][2] = {{0, 0}, {0, 0}};
long long fibo_arr[2][2] = {{1, 1}, {1, 0}};
long long fibo_inv_arr[2][2] = {{0, 1}, {1, M-1}};

struct matrix{
	long long arr[2][2];
	
	matrix(long long _arr[2][2]) {
		for(int i=0; i<2; i++) {
			for(int j=0; j<2; j++) {
				arr[i][j] = _arr[i][j];
			}
		}
	}
	
	matrix mul(matrix other) {
		matrix res(id);
		for(int i=0; i<2; i++) {
			for(int j=0; j<2; j++) {
				res.arr[i][j] = arr[i][0]*other.arr[0][j]%M + arr[i][1]*other.arr[1][j]%M;
				res.arr[i][j] %= M;
			}
		}
		return res;
	}
	
	void mul_set(matrix other) {
		matrix res = mul(other);
		for(int i=0; i<2; i++) {
			for(int j=0; j<2; j++) arr[i][j] = res.arr[i][j];
		}
	}
	
	matrix expo(long long n) {
		if(n==0) {
			return matrix(id);
		}
		if(n&1) {
			return mul(expo(n-1));
		}
		matrix half = expo(n/2);
		return half.mul(half);
	}
};	


matrix * sum(matrix *A, matrix *B) {
	long long arr[2][2];
	for(int i=0; i<2; i++) {
		for(int j=0; j<2; j++) {
			arr[i][j] = A->arr[i][j] + B->arr[i][j];
			arr[i][j] %= M;
		}
	}
	return new matrix(arr);
}

struct node {
	int s, e, mid;
	node *l, *r;
	matrix *val, *lazy;
	//val stores a column vector (F_i+1, F_i)
	//lazy stores a matrix multiplied on the whole range
	
	node (int _s, int _e) : s(_s), e(_e) {
		mid = (s+e)/2;
		lazy = new matrix(id);
		
		if(s==e) {
			//initially, i = 0, so store (F_1, F_0) = (1, 0)
			val = new matrix(id);
		}
		else {
			l = new node(s, mid);
			r = new node(mid+1, e);
			val = sum(l->val, r->val);
		}
	}
	
	void prop() {
		val->mul_set(*lazy);
		if(s!=e) {
			l->lazy->mul_set(*lazy);
			r->lazy->mul_set(*lazy);
		}
		lazy = new matrix(id);
	}
	
	void update(int a, int b, matrix v) {
		prop();
		if(s==a && e==b) lazy->mul_set(v);
		else {
			if(b<=mid) l->update(a, b, v);
			else if(a>mid) r->update(a, b, v);
			else l->update(a, mid, v), r->update(mid+1, b, v);
			l->prop(), r->prop();
			val = sum(l->val, r->val);
			
		}
	}
	
	matrix *query(int a, int b) {
		prop();
		if(s==a && e==b) return val;
		if(b<=mid) return l->query(a, b);
		if(a>mid) return r->query(a, b);
		return sum(l->query(a, mid), r->query(mid+1, b));
	}
} *root;


int main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	int n, q;
	cin >> n >> q;
	root = new node(1, n);

	matrix fibo(fibo_arr);
	matrix fibo_inv(fibo_inv_arr);
			
	while(q--) {
		int t;
		cin >> t;
		if(t==1) {
			int l, r, v;
			cin >> l >> r >> v;
			//add +v to range, so multiply by fibo^v
			if(v>0) root->update(l, r, fibo.expo(v));
			else if(v<0) root->update(l, r, fibo_inv.expo(-v));
		}
		else if(t==2) {
			int l, r;
			cin >> l >> r;
			matrix *res = root->query(l, r);
			cout << res->arr[1][0] << '\n';
		}
	}
}
	
