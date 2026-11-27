// 外部入力: 0-indexed / 半開区間 [l, r)
// 内部処理: 1-indexed 遅延評価セグメント木（区間加算・区間代入に対応）
class lazysegtree {
    ll size = 0, height = 0;
    vector<ll> tree;
    vector<ll> lazy_set;   // 区間代入の遅延値
    vector<bool> has_set;  // 代入の遅延があるか
    vector<ll> lazy_add;   // 区間加算の遅延値
    vector<ll> len;        // 各ノードの担当区間幅（Sum用）
    function<ll(ll, ll)> op;
    ll id = 0;
    bool is_sum = false;

    // 親ノード k を左右の子から再計算
    void recalc(ll k) {
        tree[k] = op(tree[2 * k], tree[2 * k + 1]);
    }

    // ノード k に「区間代入 x」を適用
    void apply_set(ll k, ll x) {
        tree[k] = is_sum ? x * len[k] : x;
        if (k < size) {
            lazy_set[k] = x;
            has_set[k] = true;
            lazy_add[k] = 0; // 代入されたので以前の加算はリセット
        }
    }

    // ノード k に「区間加算 x」を適用
    void apply_add(ll k, ll x) {
        tree[k] += is_sum ? x * len[k] : x;
        if (k < size) {
            if (has_set[k]) lazy_set[k] += x; // 代入待ちがあればそこに足す
            else            lazy_add[k] += x;
        }
    }

    // ノード k の遅延を左右の子へ伝える
    void push(ll k) {
        if (has_set[k]) {
            apply_set(2 * k, lazy_set[k]);
            apply_set(2 * k + 1, lazy_set[k]);
            has_set[k] = false;
        }
        if (lazy_add[k] != 0) {
            apply_add(2 * k, lazy_add[k]);
            apply_add(2 * k + 1, lazy_add[k]);
            lazy_add[k] = 0;
        }
    }

    // 境界をまたぐ祖先の遅延を上から落とす
    void push_ancestors(ll l, ll r) {
        for (ll i = height; i >= 1; i--) {
            if (l % (1LL << i) != 0) push(l >> i);
            if (r % (1LL << i) != 0) push((r - 1) >> i);
        }
    }

    // 境界をまたぐ祖先の値を下から再計算
    void recalc_ancestors(ll l, ll r) {
        for (ll i = 1; i <= height; i++) {
            if (l % (1LL << i) != 0) recalc(l >> i);
            if (r % (1LL << i) != 0) recalc((r - 1) >> i);
        }
    }

    // 内部配列の共通初期化
    void init(ll n) {
        size = 1;
        height = 0;
        while (size < n) {
            size *= 2;
            height++;
        }
        tree.assign(2 * size, id);
        lazy_set.assign(size, 0);
        has_set.assign(size, false);
        lazy_add.assign(size, 0);

        len.assign(2 * size, 1);
        for (ll i = size - 1; i >= 1; i--) {
            len[i] = len[2 * i] + len[2 * i + 1];
        }
    }

public:
    lazysegtree() = default;

    // 要素数 n で構築（初期値はすべて identity）
    lazysegtree(ll n, function<ll(ll, ll)> op_func, ll identity, bool sum_mode = false)
        : op(op_func), id(identity), is_sum(sum_mode) {
        init(n);
    }

    // 配列 v から O(N) で構築
    lazysegtree(const vector<ll>& v, function<ll(ll, ll)> op_func, ll identity, bool sum_mode = false)
        : op(op_func), id(identity), is_sum(sum_mode) {
        ll n = (ll)v.size();
        init(n);
        for (ll i = 0; i < n; i++) {
            tree[size + i] = v[i];
        }
        for (ll i = size - 1; i >= 1; i--) {
            recalc(i);
        }
    }

    // 1点代入: インデックス p (0-indexed) の値を x に書き換える
    void set(ll p, ll x) {
        p += size;
        for (ll i = height; i >= 1; i--) {
            push(p >> i);
        }
        tree[p] = x;
        for (ll i = 1; i <= height; i++) {
            recalc(p >> i);
        }
    }

    // 1点加算: インデックス p (0-indexed) に x を足す
    void add(ll p, ll x) {
        p += size;
        for (ll i = height; i >= 1; i--) {
            push(p >> i);
        }
        tree[p] += x;
        for (ll i = 1; i <= height; i++) {
            recalc(p >> i);
        }
    }

    // 区間加算: [l, r) に x を足す
    void add(ll l, ll r, ll x) {
        if (l >= r) return;
        l += size;
        r += size;
        push_ancestors(l, r);
        ll l0 = l, r0 = r;
        while (l < r) {
            if (l % 2 == 1) apply_add(l++, x);
            if (r % 2 == 1) apply_add(--r, x);
            l /= 2;
            r /= 2;
        }
        recalc_ancestors(l0, r0);
    }

    // 区間代入: [l, r) を x に書き換える
    void update(ll l, ll r, ll x) {
        if (l >= r) return;
        l += size;
        r += size;
        push_ancestors(l, r);
        ll l0 = l, r0 = r;
        while (l < r) {
            if (l % 2 == 1) apply_set(l++, x);
            if (r % 2 == 1) apply_set(--r, x);
            l /= 2;
            r /= 2;
        }
        recalc_ancestors(l0, r0);
    }

    // 1点取得: インデックス p (0-indexed) の現在の値を取得
    ll get(ll p) {
        p += size;
        for (ll i = height; i >= 1; i--) {
            push(p >> i);
        }
        return tree[p];
    }

    // 区間取得: [l, r) の演算結果
    ll query(ll l, ll r) {
        if (l >= r) return id;
        l += size;
        r += size;
        push_ancestors(l, r);
        ll left = id, right = id;
        while (l < r) {
            if (l % 2 == 1) left = op(left, tree[l++]);
            if (r % 2 == 1) right = op(tree[--r], right);
            l /= 2;
            r /= 2;
        }
        return op(left, right);
    }
};

// よく使う演算のファクトリ（サイズ指定 / 初期配列指定の両対応）
namespace LazySeg {
    constexpr ll INF = 1LL << 60;

    lazysegtree Sum(ll n) { return lazysegtree(n, [](ll a, ll b) { return a + b; }, 0, true); }
    lazysegtree Min(ll n) { return lazysegtree(n, [](ll a, ll b) { return min(a, b); }, INF, false); }
    lazysegtree Max(ll n) { return lazysegtree(n, [](ll a, ll b) { return max(a, b); }, -INF, false); }

    lazysegtree Sum(const vector<ll>& v) { return lazysegtree(v, [](ll a, ll b) { return a + b; }, 0, true); }
    lazysegtree Min(const vector<ll>& v) { return lazysegtree(v, [](ll a, ll b) { return min(a, b); }, INF, false); }
    lazysegtree Max(const vector<ll>& v) { return lazysegtree(v, [](ll a, ll b) { return max(a, b); }, -INF, false); }
}
