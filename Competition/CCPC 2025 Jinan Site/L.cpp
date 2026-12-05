#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 2e6 + 5;

int n, q, tr[N], a[N], nxt[N], b[N];

int lowbit(int x)
{
  return x & (-x);
}

void add(int x, int v)
{
  for (int i = x; i <= n; i += lowbit(i))
    tr[i] += v;
}

int query(int x)
{
  int res = 0;
  for (int i = x; i; i -= lowbit(i))
    res += tr[i];
  return res;
}

void solve()
{
  cin >> n >> q;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  int k = n, idx = 1;
  while (k != idx)
  {
    a[++k] = min(a[idx], a[idx + 1]);
    nxt[idx] = nxt[idx + 1] = k;
    idx += 2;
  }
  // vector<int> b(n+5);
  for (int i = 1; i <= k; i += 2)
  {
    b[(i + 1) / 2] = max(a[i], a[i + 1]);
    add((i + 1) / 2, b[(i + 1) / 2]);
  }
  while (q--)
  {
    char op;
    cin >> op;
    if (op == 'A')
    {
      int l, r;
      cin >> l >> r;
      cout << query(r) - query(l - 1) << endl;
    }
    else
    {
      int x, y;
      cin >> x >> y;
      swap(a[x], a[y]);
      if ((x + 1) / 2 == (y + 1) / 2)
        continue;
      while (nxt[x] && nxt[y])
      {
        int diff;
        if (x & 1)
          diff = max(a[x + 1], a[x]) - b[(x + 1) / 2],
          a[nxt[x]] = min(a[x + 1], a[x]);
        else
          diff = max(a[x], a[x - 1]) - b[(x + 1) / 2],
          a[nxt[x]] = min(a[x], a[x - 1]);
        if (diff)
          add((x + 1) / 2, diff);
        b[(x + 1) / 2] += diff;
        if (y & 1)
          diff = max(a[y + 1], a[y]) - b[(y + 1) / 2],
          a[nxt[y]] = min(a[y + 1], a[y]);
        else
          diff = max(a[y], a[y - 1]) - b[(y + 1) / 2],
          a[nxt[y]] = min(a[y - 1], a[y]);
        if (diff)
          add((y + 1) / 2, diff);
        b[(y + 1) / 2] += diff;
        x = nxt[x], y = nxt[y];
      }
    }
  }
}

signed main()
{
  int t = 1;
  while (t--)
    solve();
}