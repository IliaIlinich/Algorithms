#include <bits/stdc++.h>
using namespace std;

struct segTree {
    vector<int> tree;
    int size{};

    void init(const int n) {
        size = 1;
        while (size < n) size *= 2;
        tree.assign(2 * size - 1, 0);
    }

    void set(const int i, const int v, const int x, const int lx, const int rx) {
        if (rx - lx == 1) {
            tree[x] = v;
            return;
        }
        if (const int m = (lx + rx) / 2; i < m) {
            set(i, v, 2 * x + 1, lx, m);
        } else {
            set(i, v, 2 * x + 2, m, rx);
        }
        tree[x] = tree[2 * x + 1] + tree[2 * x + 2];
    }

    void set(const int i, const int v) {
        set(i, v, 0, 0, size);
    }

    int sum(const int l, const int r, const int x, const int lx, const int rx) {
        if (l >= rx || lx >= r) return 0;
        if (l <= lx && rx <= r) return tree[x];
        const int m = (lx + rx) / 2;
        const int s1 = sum(l, r, 2 * x + 1, lx, m);
        const int s2 = sum(l, r, 2 * x + 2, m, rx);
        return s1 + s2;
    }

    int sum(const int l, const int r) {
        return sum(l, r, 0, 0, size);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    segTree st;
    st.init(n);
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        st.set(i, x);
    }

    for (int t = 0; t < m; ++t) {
        int c; // command
        cin >> c;
        if (c == 1) {
            int i, v;
            cin >> i >> v;
            st.set(i, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.sum(l, r) << '\n';
        }
    }

    return 0;
}

// 5 5
// 5 4 2 3 5
// 2 0 3
// 1 1 1
// 2 0 3
// 1 3 1
// 2 0 5
//
// Input
// The first line contains two integers n and m (1≤n,m≤100000), the size of the array and the number of operations. The next line contains n numbers ai, the initial state of the array (0≤ai≤109). The following lines contain the description of the operations. The description of each operation is as follows:
//
//     1 i v: set the element with index i to v (0≤i<n, 0≤v≤109).
//     2 l r: calculate the sum of elements with indices from l to r−1 (0≤l<r≤n).
//
// Output
//
// For each operation of the second type print the corresponding sum.