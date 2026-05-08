#include <bits//stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
typedef tree<long long, null_type, less<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_set;
typedef tree<long long, null_type, less_equal<long long>, rb_tree_tag,
             tree_order_statistics_node_update>
    ordered_multiset;
#define ll long long
#define ld long double
#define iloop(m, h) for (ll i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define lloop(m, h) for (auto l = m; l != h; l += (m < h ? 1 : -1))
#define iloop_(m, h, g) for (auto i = m; i != h; i += g)
#define jloop_(m, h, g) for (auto j = m; j != h; j += g)
#define kloop_(m, h, g) for (auto k = m; k != h; k += g)
#define lloop_(m, h, g) for (auto l = m; l != h; l += g)
#define getchar_unlocked _getchar_nolock // comment before submission
#define pll pair<ll, ll>
#define plll pair<ll, pll>
#define pllll pair<pll, pll>
#define vll vector<ll>
#define qll queue<ll>
#define dll deque<ll>
#define pqll priority_queue<ll>
#define gll greater<ll>
#define INF 1000000000000000
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
bool isprime(ll num) {
  ll sqr = sqrt(num);
  for (ll i = 2; i <= sqr; i++) {
    if (num%i==0){
      return false;
    }
  }
  return true;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	ll n, s;
	cin >> n >> s;
	ll count = 2;
	while (n != 0) {
		if (isprime(count) == true) {
			n--;
		}
		count++;
	}
	count--;
	string res = "";
	n = count;
	//cout << n << "g";
	if (n >= 1000000) {res += "one million "; n -= 1000000;}
	if (n == 0) res = "zero";
	string ones[10] = {"", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine"};
	string teens[10] = {"ten", "eleven", "twelve", "thirteen", "fourteen", "fifteen", "sixteen", "seventeen", "eighteen", "nineteen"};
	string tens[10] = {"", "ten", "twenty", "thirty", "forty", "fifty", "sixty", "seventy", "eighty", "ninety"};
	ll t = n/1000;
	if (t) {
		if (t >= 100) res += ones[t/100] + " hundred ";
		if (t%100 >= 20) res += tens[(t%100)/10] + " " + ones[t%10] + " ";
		else if (t%100 >= 10) res += teens[(t%100)-10] + " ";
		else res += ones[t%10] + " ";
		res += "thousand";
		if (n%1000) res += " ";
	}
	t = n%1000;
	if (t >= 100) res += ones[t/100] + " hundred" + (t%100 ? " " : "");
	if (t%100 >= 20) res += tens[(t%100)/10] + (t%10 ? " " : "") + ones[t%10] + "";
	else if (t%100 >= 10) res += teens[(t%100)-10] + "";
	else res += ones[t%10];
	//cout << res << "\n";
	res[0] = toupper(res[0]);
	string gg = "";
	getline(cin, gg);
	while (s--) {
		getline(cin, gg);
		//cout << gg << "?";
		cout << (gg == res ? "Correct!\n" : "Wrong!\n");
	}
}
