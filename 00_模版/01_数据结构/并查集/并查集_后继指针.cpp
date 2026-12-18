/* =====================================================
并查集_后继指针

【用途】
  把并查集当「下一个未占用位置」的指针用：find_root(x) 返回 ≥ x 的第一个还没被认领的下标。
  典型场景：离线倒序处理区间赋值（后写的覆盖先写的）、座位 / 资源分配、删除元素后找后继、
            区间染色、「每个位置只处理一次」的均摊优化。
【输入】
  dsu_init(n)：下标取值 1..n，n + 1 是哨兵（表示「后面没有空位了」）。
  occupy(l, r, fn)：把 [l, r] 内每个还没被认领的位置交给 fn 处理一次。
【输出】
  find_root(x) 返回下标；occupy 通过回调逐个处理位置。
  offline_range_assign 返回每个位置最终的值（数组 init 为初值，Ops 按时间顺序给出）。
【复杂度】
  每次 find_root 均摊 O(α(n))；整个 occupy([1, n]) 总共 O(n α(n))，因为每个位置只会被认领一次。
【易错提醒】
  1. fa 要开 n + 2 且 fa[n + 1] = n + 1，否则 pos + 1 越界。
  2. 认领 pos 之后必须先 fa[pos] = find_root(pos + 1)，再让 pos = find_root(pos)。
  3. 离线倒序是关键：从最后一次操作往前扫，某个位置第一次被认领时的值就是最终值。
  4. find_root 必须带路径压缩，否则链式退化到 O(n) 每次。
  5. 它是「找下一个空位」不是「区间染色」，区间赋值要逐个位置认领。
===================================================== */
vector<int> fa;

void dsu_init(int n)
{
    fa.resize(n + 2);
    for (int i = 1; i <= n + 1; i++)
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

void occupy(int l, int r, const function<void(int)> &fn)
{
    for (int pos = find_root(l); pos <= r; pos = find_root(pos))
    {
        fn(pos);
        fa[pos] = find_root(pos + 1);
    }
}

struct RangeAssignOp
{
    int l, r;
    ll v;
};

vector<ll> offline_range_assign(int n, const vector<RangeAssignOp> &ops, vector<ll> init)
{
    dsu_init(n);
    for (int i = (int)ops.size() - 1; i >= 0; i--)
    {
        int l = ops[i].l;
        int r = ops[i].r;
        ll v = ops[i].v;
        occupy(l, r, [&](int pos)
        {
            init[pos] = v;
        });
    }
    return init;
}

/* ==================== 调用示例（贴进自己的 main） ====================
    int n, q;
    cin >> n >> q;
    vector<ll> a(n + 1);
    for (int i = 1; i <= n; i++)
        cin >> a[i];

    vector<RangeAssignOp> ops(q);
    for (int i = 0; i < q; i++)
        cin >> ops[i].l >> ops[i].r >> ops[i].v;

    vector<ll> ans = offline_range_assign(n, ops, a);
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " \n"[i == n];

    // 纯粹找下一个空位：
    // dsu_init(n);
    // int p = find_root(l);
   ==================================================================== */
