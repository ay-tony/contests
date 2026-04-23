#ifndef BIT_HPP
#define BIT_HPP

#include <cassert>
#include <concepts>
#include <vector>

template <typename T>
  requires requires(T a, T b) {
    requires std::default_initializable<T>;
    a += b;
    a -= b;
    a - b;
  }
class bit_t {
public:
  std::vector<T> tree;

  bit_t(size_t n) { tree.resize(n + 1); }

  static size_t lb(size_t x) { return x & -x; }

  size_t size() const { return tree.size() - 1; }

  void add(const T &val, size_t pos) {
    pos++;
    while (pos < tree.size()) {
      tree[pos] += val;
      pos += lb(pos);
    }
  }

  T query(size_t pos) const {
    pos++;
    T ans{};
    while (pos) {
      ans += tree[pos];
      pos -= lb(pos);
    }
    return ans;
  }

  void set(const T &val, size_t pos) { add(val - query(pos, pos), pos); }

  T query(size_t l, size_t r) const { return query(r) - query(l - 1); }
};

#endif // BIT_HPP
