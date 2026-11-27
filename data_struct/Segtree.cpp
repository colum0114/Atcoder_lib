// 外部入力: 0-indexed / 半開区間 [l, r)
// 内部処理: 1-indexed セグメント木（C++17以降）
template <typename T = ll>
class segtree {
    ll size = 0;
    vector<T> tree;
    function<T(T, T)> op;
    T id{};

    void recalc(ll i) {
        tree[i] = op(tree[i * 2], tree[i * 2 + 1]);
    }

public:
    segtree() = default;

    segtree(ll n, function<T(T, T)> op_func, T identity)
        : op(op_func), id(identity) {
        size = 1;
        while (size < n) size *= 2;
        tree.assign(2 * size, id);
    }

    // 配列 v から O(N) で構築
    segtree(const vector<T>& v, function<T(T, T)> op_func, T identity)
        : op(op_func), id(identity) {
        ll n = (ll)v.size();
        size = 1;
        while (size < n) size *= 2;
        tree.assign(2 * size, id);
        for (ll i = 0; i < n; i++) tree[size + i] = v[i];
        for (ll i = size - 1; i >= 1; i--) recalc(i);
    }

    // 1点代入: a[pos] = x
    void set(ll pos, T x) {
        ll i = pos + size;
        tree[i] = x;
        while (i > 1) {
            i /= 2;
            recalc(i);
        }
    }

    // 互換用エイリアス
    void update(ll pos, T x) { set(pos, x); }

    // 1点加算: a[pos] += x
    void add(ll pos, T x) {
        ll i = pos + size;
        tree[i] += x;
        while (i > 1) {
            i /= 2;
            recalc(i);
        }
    }

    // 1点取得: a[pos] を O(1) で取得
    T get(ll pos) const {
        return tree[pos + size];
    }

    // 区間取得: [l, r) の演算結果
    T query(ll l, ll r) const {
        T left = id, right = id;
        l += size;
        r += size;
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
namespace Seg {
    constexpr ll INF = 1LL << 60;
    segtree<ll> Sum(ll n)  { return segtree<ll>(n, [](ll a, ll b) { return a + b; }, 0); }
    segtree<ll> Min(ll n)  { return segtree<ll>(n, [](ll a, ll b) { return min(a, b); }, INF); }
    segtree<ll> Max(ll n)  { return segtree<ll>(n, [](ll a, ll b) { return max(a, b); }, -INF); }
    segtree<ll> Gcd(ll n)  { return segtree<ll>(n, [](ll a, ll b) { return gcd(a, b); }, 0); }
    segtree<ll> Xor(ll n)  { return segtree<ll>(n, [](ll a, ll b) { return a ^ b; }, 0); }
    segtree<ll> Prod(ll n) { return segtree<ll>(n, [](ll a, ll b) { return a * b; }, 1); }
    segtree<ll> ModProd(ll n, ll mod) {
        return segtree<ll>(n, [mod](ll a, ll b) { return (a % mod) * (b % mod) % mod; }, 1 % mod);
    }

    segtree<ll> Sum(const vector<ll>& v)  { return segtree<ll>(v, [](ll a, ll b) { return a + b; }, 0); }
    segtree<ll> Min(const vector<ll>& v)  { return segtree<ll>(v, [](ll a, ll b) { return min(a, b); }, INF); }
    segtree<ll> Max(const vector<ll>& v)  { return segtree<ll>(v, [](ll a, ll b) { return max(a, b); }, -INF); }
    segtree<ll> Gcd(const vector<ll>& v)  { return segtree<ll>(v, [](ll a, ll b) { return gcd(a, b); }, 0); }
    segtree<ll> Xor(const vector<ll>& v)  { return segtree<ll>(v, [](ll a, ll b) { return a ^ b; }, 0); }
    segtree<ll> Prod(const vector<ll>& v) { return segtree<ll>(v, [](ll a, ll b) { return a * b; }, 1); }
    segtree<ll> ModProd(const vector<ll>& v, ll mod) {
        return segtree<ll>(v, [mod](ll a, ll b) { return (a % mod) * (b % mod) % mod; }, 1 % mod);
    }
}
