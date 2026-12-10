#include <bits/stdc++.h>
using namespace std;
using ll = long long;


int main() {
	int n; cin >> n;
	vector<int> a(n);
	for(int & x: a) {cin >> x;}

};




























// int main() {
// 	int n;
// 	cin >> n;
// 	vector<ll> weights(n);
// 	for (ll &w : weights) { cin >> w; }

// 	ll ans = INT64_MAX;
// 	for (int mask = 0; mask < (1 << n); mask++) {
// 		ll sum1 = 0;
// 		ll sum2 = 0;
// 		for (int i = 0; i < n; i++) {
// 			// Check if the ith bit is toggled
// 			if (mask & (1 << i)) {
// 				// If it is, the apple is included in sum1
// 				sum1 += weights[i];
// 			} else {
// 				sum2 += weights[i];
// 			}
// 		}
// 		ans = min(ans, abs(sum1 - sum2));
// 	}

// 	cout << ans << endl;
// }



#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n;
vector<long long> weights;

ll recurse_apples(int index, ll sum1, ll sum2) {
	// We've added all apples- return the absolute difference
	if (index == n) { return abs(sum1 - sum2); }

	// Try adding the current apple to either the first or second set
	return min(recurse_apples(index + 1, sum1 + weights[index], sum2),
	           recurse_apples(index + 1, sum1, sum2 + weights[index]));
}

int main() {
	cin >> n;
	weights.resize(n);
	for (int i = 0; i < n; i++) { cin >> weights[i]; }

	// Solve the problem starting at apple 0 with both sets being empty
	cout << recurse_apples(0, 0, 0) << endl;
}
