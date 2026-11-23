/* =====================================================
整除分块

【用途】
  把 floor(k / i) 相同的连续下标合成一段；示例求 sum_{i=1..n}(k % i)。
【输入】
  quotient_blocks：非负整数 k、正整数 limit，回调接收区间 [l, r] 和商 q。
  sum_remainders：非负整数 n、k。
【输出】
  quotient_blocks：依次处理 1 <= i <= min(k, limit) 的所有非零商区间。
  sum_remainders：余数和，以 __int128 返回。
【复杂度】
  O(sqrt(k)) 个区间；每个区间的回调耗时另计。
【易错提醒】
  1. 右端点是 min(limit, k / (k / l))；i > k 时商为 0，不进入回调。
  2. 乘法及等差数列求和要先转 __int128，避免 long long 溢出。
  3. 回调只处理非零商；若需要零商区间，须单独处理 [k + 1, limit]。
===================================================== */
template <class F>
void quotient_blocks(ll k, ll limit, F process)
{
    if (k <= 0 || limit <= 0)
    {
        return;
    }

    ll l = 1;
    while (l <= k && l <= limit)
    {
        ll q = k / l;
        ll r = min(limit, k / q);
        process(l, r, q);
        if (r == k || r == limit)
        {
            break;
        }
        l = r + 1;
    }
}

__int128 sum_remainders(ll n, ll k)
{
    __int128 ans = (__int128)n * k;
    quotient_blocks(k, n, [&](ll l, ll r, ll q)
    {
        __int128 count = r - l + 1;
        __int128 sum = ((__int128)l + r) * count / 2;
        ans -= q * sum;
    });
    return ans;
}

/* ==================== 调用示例（贴进自己的 main） ====================
    ll n, k;
    cin >> n >> k;
    __int128 ans = sum_remainders(n, k);
    cout << (ll)ans << '\n';  // 仅在答案保证处于 long long 范围内时转换
   ==================================================================== */
