#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define fastio() {ios::sync_with_stdio(0); cin.tie(0);}
const int MAXN = 1e5 + 5, MOD = 998244353;
ll N, M;
vector<int> perm;

ll cnt = 0;
int vis[MAXN];
ll solve(ll N, ll M) {
	ll ans = 0;
	perm.resize(N);
	iota(perm.begin(), perm.end(), 0); 
	do {
		fill(vis, vis + N, 0);
		bool flag = true;
		for (int i = 0; i < N; i++) {
			if (vis[i]) continue;
			int len = 0, u = i;
			do {
				vis[u] = 1;
				len++;
				u = perm[u];
			} while (u != i);
			if (M % len != 0) {
				flag = false;
				break;
			}
		}
		if (flag) ans++;
	} while (next_permutation(perm.begin(), perm.end()));
	return ans;
}

int main() {
	fastio();
	cin >> N >> M;
	auto t1 = chrono::steady_clock::now();
	ll ans = solve(N, M);
	auto t2 = chrono::steady_clock::now();

	double t = chrono::duration<double, milli>(t2 - t1).count();

	cout << "time:" << t << "ms\n";
	cout << "ans:" << ans << '\n';

	return 0;
}
