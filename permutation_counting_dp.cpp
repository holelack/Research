#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
#define fastio() {ios::sync_with_stdio(0); cin.tie(0);}
const ll MAXN = 1e5 + 5, MOD = 998244353, ROOT = 3;
int N, M;
ll dp[MAXN];
vector<int> divisors;
ll inv[MAXN];

ll modPow(ll a, ll n) {
	ll res = 1;
	while (n > 0) {
		if (n & 1) res = res * a % MOD;
		a = a * a % MOD;
		n /= 2;
	}
	return res;
}

void preprocess(int N, int M) {
	divisors.clear();
	fill(dp, dp + N + 1, 0);

	inv[1] = 1;
	for (int i = 2; i <= N; i++) 
		inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;

	for (int d = 1; d <= M; d++)
		if (M % d == 0) divisors.push_back(d);

	dp[0] = 1;
}

ll solve(int N) {
	ll fact = 1;

	for (int i = 1; i <= N; i++) {
		for (int d : divisors) {
			if (d > i) break;
			dp[i] += dp[i - d];
		}
		dp[i] = dp[i] % MOD * inv[i] % MOD;
		fact = fact * i % MOD;
	}

	return dp[N] * fact % MOD;
}

int main() {
	fastio();
	cin >> N >> M;

	auto t1 = chrono::steady_clock::now();
	preprocess(N, M);
	auto t2 = chrono::steady_clock::now();
	ll ans = solve(N);
	auto t3 = chrono::steady_clock::now();

	double pre = chrono::duration<double, milli>(t2 - t1).count();
	double calc = chrono::duration<double, milli>(t3 - t2).count();
	double total = chrono::duration<double, milli>(t3 - t1).count();
	
	cout << "preprocess:" << pre << "ms\n";
	cout << "calc:" << calc << "ms\n";	
	cout << "total:" << total << "ms\n";
	cout << "ans:" << ans << '\n';

	return 0;
}
