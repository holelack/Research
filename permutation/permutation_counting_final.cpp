#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = long long;
#define fastio() {ios::sync_with_stdio(0); cin.tie(0);}
const ll MAXN = 1e5 + 5, MOD = 998244353, ROOT = 3;
ll N, M;
int inv[MAXN];

int modPow(ll a, ll n) {
	int res = 1;
	while (n > 0) {
		if (n & 1) res = res * a % MOD;
		a = a * a % MOD;
		n /= 2;
	}
	return res;
}

void preprocess(ll N, ll M) {
	/*
	p = qi + r
	qi+r = 0 (mod p)
	qi = -r(mod p)
	i^-1 = qr^-1 (mod p)
	i^-1 = (floor(p/i)) (p mod i)^-1 (mod p)
	inv[i] = MOD - (ll)(MOD / i)*inv[MOD%i] % MOD
	*/
	inv[1] = 1;
	for (int i = 2; i <= N; i++)
		inv[i] = MOD - (ll)(MOD / i) * inv[MOD % i] % MOD;
}

void ntt(vector<ll>& a, ll w) {
	int n = a.size();
	if (n <= 1) return;
	vector<ll> even(n / 2), odd(n / 2);
	for (int i = 0; i < n / 2; i++) {
		even[i] = a[2 * i];
		odd[i] = a[2 * i + 1];
	}

	ntt(even, w * w % MOD);
	ntt(odd, w * w % MOD);

	ll x = 1;
	for (int i = 0; i < n / 2; i++) {
		ll t = x * odd[i];
		a[i] = (even[i] + t) % MOD;
		a[i + n / 2] = ((even[i] - t) % MOD + MOD) % MOD;
		x = x * w % MOD;
	}
}

vector<ll> conv(vector<ll> a, vector<ll> b) {
	if (a.empty() || b.empty()) return { 0 };
	int len = (a.size() - 1) + (b.size() - 1) + 1;
	int n = 1;
	while (n < len) n *= 2;
	a.resize(n); b.resize(n);

	ll w = modPow(ROOT, (MOD - 1) / n);

	for (int i = 0; i < n; i++) a[i] = (a[i] % MOD + MOD) % MOD;
	for (int i = 0; i < n; i++) b[i] = (b[i] % MOD + MOD) % MOD;

	ntt(a, w); ntt(b, w);

	vector<ll> c(n);

	for (int i = 0; i < n; i++) c[i] = a[i] * b[i] % MOD;

	ntt(c, modPow(w, MOD - 2));
	int inv_n = modPow(n, MOD - 2);
	for (int i = 0; i < n; i++) c[i] = c[i] * inv_n % MOD;

	c.resize(len);
	return c;
}

struct Poly {
	vector<ll> a;

	Poly() {
		a = { 0 };
	}
	Poly(ll n) : a(n) {}
	Poly(vector<ll> coef) : a(move(coef)) {}
	Poly(initializer_list<ll> coef) : a(coef) {} // Poly({a,b,c})

	int get(int i) const {
		return (a.size() > i) ? a[i] : 0;
	}

	Poly operator+(const Poly& o) const {
		int len = max(a.size(), o.a.size());
		Poly ret(len);
		for (int i = 0; i < len; i++) ret.a[i] = get(i) + o.get(i);
		return ret;
	}

	Poly operator-(const Poly& o) const {
		int len = max(a.size(), o.a.size());
		Poly ret(len);
		for (int i = 0; i < len; i++) ret.a[i] = get(i) - o.get(i);
		return ret;
	}

	Poly operator*(const Poly& o) const {
		Poly ret;
		ret.a = conv(a, o.a);
		return ret;
	}

	Poly cut(int n) const {
		Poly ret(n);
		copy_n(a.begin(), min(n, (int)a.size()), ret.a.begin());
		return ret;
	}

	Poly Integrate() const {
		Poly ret(a.size() + 1);
		ret.a[0] = 0;
		for (int i = 1; i < ret.a.size(); i++) {
			ret.a[i] = a[i - 1] * modPow(i, MOD - 2) % MOD;
		}
		return ret;
	}

	Poly Derivative() const {
		if (a.size() <= 1) return Poly({ 0 });
		Poly ret(a.size() - 1);
		for (int i = 0; i < ret.a.size(); i++) {
			ret.a[i] = a[i + 1] * (i + 1) % MOD;
		}
		return ret;
	}

	Poly Inv(int n) const {
		Poly H({ modPow(a[0],MOD - 2) });

		for (int i = 1; i < n; i *= 2) {
			int len = min(2 * i, n);
			Poly G = cut(len);

			H = (H * (Poly({ 2 }) - H * G)).cut(len);
		}

		return H;
	}

	Poly Ln(int n) const {
		Poly ret({ 0 }); // int_{0}^{x} p(x) dt -> 상수항 0
		ret = (Derivative() * Inv(n)).cut(n - 1).Integrate();
		return ret;
	}

	Poly Exp(int n) const {
		assert(a[0] == 0); // exp(F)의 각 계수가 유한 개의 항으로 결정되도록 F(0)=0을 요구한다.
		Poly H({ 1 }); // exp(0)=1

		for (int i = 1; i < n; i *= 2) {
			ll len = min(2 * i, n);
			Poly G = cut(len);

			H = (H * (Poly({ 1 }) + G - H.Ln(len))).cut(len);
		}

		return H;
	}
};

ll solve(ll N, ll M) {
	Poly F(N + 1);
	for (int d = 1; d <= min(N,M); d++) {
		if (M % d) continue;
		F.a[d] = modPow(d, MOD - 2);
	}

	Poly G(N + 1);
	G = F.Exp(N + 1);
	ll fact = 1;
	for (int i = 1; i <= N; i++) fact = fact * i % MOD;
	return G.get(N) * fact % MOD;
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
