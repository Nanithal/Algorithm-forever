#include <bits/stdc++.h>
using namespace std;
#define endl '\n' // 交互题删掉这个
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int MAXN = 5005, MAXW = 1e4 + 5;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, W, k, f[MAXN][MAXW];

struct node
{
  int w, v;
};

bool cmp(node &a, node &b)
{
  return a.w > b.w;
}

void solve()
{
  cin >> n >> W >> k;
  vector<node> a(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> a[i].w >> a[i].v;
  sort(a.begin() + 1, a.begin() + n + 1, cmp);
  priority_queue<int> heap;
  vector<int> b(n + 5);
  for (int i = 1; i <= n; i++)
  {
    heap.push(a[i].v);
    vector<int> tmp;
    while (tmp.size() < k && heap.size())
    {
      int tp = heap.top();
      tmp.push_back(tp);
      heap.pop();
    }
    for (auto &p : tmp)
      b[i] += p, heap.push(p);
  }
  for (int i = n; i; i--)
  {
    for (int j = 0; j <= W; j++)
    {
      f[i][j] = f[i + 1][j];
      if (j >= a[i].w)
        f[i][j] = max(f[i][j], f[i + 1][j - a[i].w] + a[i].v);
    }
  }
  int ans = 0;
  for (int i = 0; i <= n; i++)
  {
    ans = max(ans, b[i] + f[i + 1][W]);
  }
  cout << ans << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr); // 交互题注释掉这个和上面的#define endl '\n'
  int t = 1;
  while (t--)
    solve();
}