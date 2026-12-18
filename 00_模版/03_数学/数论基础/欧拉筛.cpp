/* =====================================================
欧拉筛（线性筛素数）

【用途】
  筛出 [2, n] 内的所有素数；每个合数只被其最小质因子筛掉一次。
【输入】
  n (int)，上界。
【输出】
  全局 is_prime（素性标记）与 primes（0-based 素数表）。
【复杂度】
  O(n)。
【易错提醒】
  1. 防溢出：循环条件必须写 1LL * i * primes[j] <= n，不能写 i * primes[j] <= n。
  2. 判断素性用 is_prime[v]，取第 k 个素数用 primes[k - 1]。
  3. sieve(n) 内部已重置 is_prime 与 primes，多组数据可以直接重新调用。
  4. 输入 n >= 1。
===================================================== */
vector<bool> is_prime;
vector<int> primes;

void sieve(int n)
{
    primes.clear();
    is_prime.assign(n + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i <= n; i++)
    {
        if (is_prime[i])
            primes.push_back(i);

        for (int j = 0; j < (int)primes.size() && 1LL * i * primes[j] <= n; j++)
        {
            is_prime[i * primes[j]] = false;
            if (i % primes[j] == 0)
                break;
        }
    }
}

void solve()
{
    int n, q;
    cin >> n >> q;
    sieve(n);

    while (q--)
    {
        int k;
        cin >> k;
        cout << primes[k - 1] << "\n";
    }
}
