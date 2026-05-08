#include <vector>
#include <iostream>
#include <tuple>
#include <algorithm>
using namespace std;

typedef long long ll;

const ll INF = INT64_MAX;

struct node {
    ll s, e;
    ll valsum;
    unsigned lazy : 2;
    node *left=nullptr, *right=nullptr;

    node (ll _s, ll _e){
        s = _s;
        e = _e;
        valsum = (e-s+1);
        lazy=0;
    }

    void makechild(){
        if (left==nullptr){
            left = new node(s, (s+e)/2); right = new node((s+e)/2+1, e);
        }
    }

    void prop(){
        if (s==e) return;
        makechild();
        if (lazy!=0){
            // cout << "hel " << lazy << endl;
            left->push(lazy);
            right->push(lazy);
            // cout << "helo " << lazy << endl;
            lazy = 0;
        }
    }

    void push(ll type){
        // cout << s << " " << e << " " << type << endl;
        if (type==1){
            valsum=0;
            lazy=1;
        } else if (type==2){
            valsum=(e-s+1);
            lazy=2;
        } else if (type==3){
            valsum=(e-s+1)-valsum;
            if (lazy == 0) lazy = 3;
            else if (lazy == 1) lazy = 2;
            else if (lazy == 2) lazy = 1;
            else if (lazy == 3) lazy = 0;
        }
    }

    ll bsta(){
        if(s == e){
            // cout << s << " " << valsum << endl;
            if (valsum > 0) return s;
            else return INF;
        }
        prop();
        // cout << s << " " << e << " " << valsum << " " << left->valsum << endl;
        if (left->valsum > 0)
            return left->bsta();
        else
            return right->bsta();
    }


    void update(ll x, ll y, ll upd){
        // cout << s << " " << e << endl;
        if (x==s && y==e){
            push(upd); return;
        }
        prop();
        if (y <= (s+e)/2){
            left->update(x, y, upd);
        } else if (x > (s+e)/2){
            right->update(x, y, upd);
        } else{
            left->update(x, (s+e)/2, upd);
            right->update((s+e)/2+1, y, upd);
        }
        valsum = left->valsum + right->valsum;
    }

    ll query(ll x, ll y){
        // cout << s << " " << e << " " << valsum << endl;
        if (x==s && y == e) return valsum;
        prop();
        if (y <= (s+e)/2){
            return left->query(x, y);
        }
        if (x>(s+e)/2){
            return right->query(x, y);
        }
        return left->query(x, (s+e)/2) + right->query((s+e)/2+1, y);
    }
};

vector<ll> indices;

int getCompressedIndex(ll a) {
	return lower_bound(indices.begin(), indices.end(), a) - indices.begin();
}

int main(){
    ll n;
    cin >> n;


    vector<tuple<ll, ll, ll>> updates(n);
    indices.push_back(1);
    for (ll i=0; i<n; i++){
        ll type; cin >> type;
        ll a, b;
        cin >> a >> b;
        updates[i] = {a, b, type};
        indices.push_back(a);
        indices.push_back(b);
        indices.push_back(a+1);
        indices.push_back(b+1);
    }
    sort(indices.begin(), indices.end());
    indices.erase(unique(indices.begin(), indices.end()), indices.end());
    node* t = new node(0, indices.size() - 1);
    // for (ll i: indices){
    //     cout << i << ' ';
    // }
    // cout << endl;




    for (auto &[a, b, type]: updates){
        // cout << a << " " << getCompressedIndex(a) << " " << b << " " << getCompressedIndex(b) << endl;
        t->update(getCompressedIndex(a), getCompressedIndex(b), type);
        // cout << t->bsta() << endl;
        cout << indices[t->bsta()] << endl; 
    }
}