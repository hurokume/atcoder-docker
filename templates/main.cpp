#include <bits/stdc++.h>
#include <atcoder/all>
using namespace std;
using namespace atcoder;
using ll = long long;

#ifdef LOCAL
template <class T>
void debug_one(const T& x) {
    if constexpr (requires { cerr << x; }) {
        cerr << x;
    } else if constexpr (requires { x.val(); }) {
        cerr << x.val();
    } else if constexpr (requires { x.first; x.second; }) {
        cerr << '(';
        debug_one(x.first);
        cerr << ", ";
        debug_one(x.second);
        cerr << ')';
    } else {
        cerr << '[';
        bool first = true;
        for (const auto& e : x) {
            if (!first) cerr << ", ";
            first = false;
            debug_one(e);
        }
        cerr << ']';
    }
}
#define debug(...) \
    (cerr << "[" #__VA_ARGS__ "] =", [&](const auto&... xs) { ((cerr << ' ', debug_one(xs)), ...); }(__VA_ARGS__), cerr << endl)
#else
#define debug(...) ((void)0)
#endif

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    return 0;
}
