#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define fastio() {ios::sync_with_stdio(0); cin.tie(0);}
constexpr int MOD = 998244353;

ll solve(int N, int M) {
    vector<int> perm(N);
    vector<char> vis(N), allowed(N + 1);
    for (int d = 1; d <= N; ++d) allowed[d] = (M % d == 0);
    ll ans = 0; // 완전탐색은 작은 N 검증용으로 원래처럼 정확한 개수를 출력한다.
    iota(perm.begin(), perm.end(), 0);
    do {
        fill(vis.begin(), vis.end(), 0);
        bool flag = true;
        for (int i = 0; i < N; i++) {
            if (vis[i]) continue;
            int len = 0, u = i;
            do {
                vis[u] = 1;
                len++;
                u = perm[u];
            } while (u != i);
            if (!allowed[len]) {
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
    int N, M;
    cin >> N >> M;
    auto t1 = chrono::steady_clock::now();
    ll ans = solve(N, M);
    auto t2 = chrono::steady_clock::now();

    double t = chrono::duration<double, milli>(t2 - t1).count();

    cout << "time:" << t << "ms\n";
    cout << "ans:" << ans << '\n';

    return 0;
}
