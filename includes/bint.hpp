#ifndef BINT_HPP
#define BINT_HPP

#include <ranges>
#include <string>
#include <vector>

class bint_t {

public:
  std::vector<short> m_val;

  bint_t() : m_val{} {}

  template <std::integral T> bint_t(T val) {
    while (val) {
      m_val.push_back(val % 10);
      val /= 10;
    }
  }

  bint_t(const std::string &val) {
    for (auto ch : val | std::views::reverse)
      m_val.push_back(ch - '0');
  }

  bint_t operator+(const bint_t &rhs) const {
    bint_t c;
    c.resize(std::max(size(), rhs.size()) + 1);
    for (size_t i{}; i + 1 < c.size(); i++) {
      short dig1{static_cast<short>((i < size()) ? m_val[i] : 0)};
      short dig2{static_cast<short>((i < rhs.size()) ? rhs.m_val[i] : 0)};
      bool carry = c.m_val[i];
      c.m_val[i] = (carry + dig1 + dig2) % 10;
      c.m_val[i + 1] += (carry + dig1 + dig2) / 10;
    }
    while (!c.zero() && c.m_val.back() == 0)
      c.m_val.pop_back();
    return c;
  }

  bool zero() const { return m_val.empty(); }

  size_t size() const { return m_val.size(); }

  void resize(size_t len) { m_val.resize(len); }

  friend std::ostream &operator<<(std::ostream &out, const bint_t &val) {
    for (auto ch : val.m_val | std::views::reverse)
      out << ch;
    if (val.zero())
      out << 0;
    return out;
  }
};
#endif // BINT_HPP
