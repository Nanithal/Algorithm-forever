
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

struct node
{
  int v;
  int loc;
};

bool com(node a, node b)
{
  return a.v > b.v;
}

node a[N];

void solve()
{
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++)
  {
    cin >> a[i].v;
    a[i].loc = i;
  }
  sort(a + 1, a + n + 1, com);
  int now = 1;
  ll ans = 0;
  for (int i = 1; i <= n; i++)
  {
    ans += abs(a[i].loc - now);
    now = a[i].loc;
  }
  cout << ans << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--)
  {
    solve();
  }
  return 0;
}
