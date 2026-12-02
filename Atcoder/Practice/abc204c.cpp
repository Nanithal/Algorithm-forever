
  #include <bits/stdc++.h>

  #define endl '\n'
  using namespace std;

  using ll = long long;
  using ull = unsigned long long;

  const int N = 2e3 + 5;
  const int INF = 0x3f3f3f3f;
  const ll INFF = 0x3f3f3f3f3f3f3f3f;

  vector<vector<int>> sa(2001);
  bool visited[2001];
  bitset<N> f[N];

  int ans = 0;

  void dfs(int x)
  {
    visited[x] = true;
    for (auto p : sa[x])
    {
      if (!visited[p])
      {
        ans++;
        dfs(p);
      }
    }
  }

  void solve()
  {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
    {
      int u, v;
      cin >> u >> v;
      sa[u].push_back(v);
    }
    ans += n;
    for (int i = 1; i <= n; i++)
    {
      memset(visited, false, sizeof(visited));
      dfs(i);
    }
    cout << ans << endl;
  }

  void solve1()
  {
    int n, m;
    cin >> n >> m;

    // 初始化可达关系
    for (int i = 1; i <= n; i++)
    {
      f[i].reset();
      f[i][i] = 1;
    }

    // 建立有向图
    for (int i = 1; i <= m; i++)
    {
      int u, v;
      cin >> u >> v;

      f[u][v] = 1;
    }

    // Bitset 优化 Floyd
    for (int k = 1; k <= n; k++)
    {
      for (int i = 1; i <= n; i++)
      {
        if (f[i][k])
          f[i] |= f[k];
      }
    }

    // 统计所有可达节点对
    ll ans = 0;

    for (int i = 1; i <= n; i++)
      ans += f[i].count();

    cout << ans << endl;
  }

  int main()
  {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--)
    {
      solve1();
    }
    return 0;
  }
