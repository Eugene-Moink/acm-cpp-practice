/* =====================================================
并查集（路径压缩）

【用途】
  维护不相交集合：合并两个集合、判断两个元素是否属于同一集合、求连通块个数。
【输入】
  dsu_init(n)：元素编号 1..n。
【输出】
  find_root(x) 返回所在集合的代表元；merge_set / same_set 直接操作全局 fa。
【复杂度】
  仅路径压缩时单次均摊 O(log n)，最坏可退化；配合按秩合并才是 O(α(n))。
【易错提醒】
  1. 必须先 dsu_init(n) 再使用；多组数据要重新初始化。
  2. 元素编号从 1 开始，fa 开 n + 1。
  3. 递归版 find_root 在链很长时可能爆栈，必要时改成迭代版。
  4. 只调用 find_root 不会合并，合并一定要调用 merge_set。
===================================================== */
vector<int> fa;

void init(int n)
{
    fa.resize(n + 1);
    for (int i = 1; i <= n; i++)
    {
        fa[i] = i;
    }
}

int find_root(int x)
{
    if (fa[x] == x)
    {
        return x;
    }
    return fa[x] = find_root(fa[x]);
}

void merge_set(int x, int y)
{
    int fx = find_root(x);
    int fy = find_root(y);
    if (fx != fy)
    {
        fa[fx] = fy;
    }
}

bool same_set(int x, int y)
{
    return find_root(x) == find_root(y);
}

/* ==================== 调用示例（贴进自己的 main） ====================
    int n, m;
    cin >> n >> m;
    init(n);

    while (m--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
            merge_set(x, y);
        else
            cout << (same_set(x, y) ? "Yes\n" : "No\n");
    }
   ==================================================================== */
