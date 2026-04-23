#ifndef MINT_HPP
#define MINT_HPP

#include <concepts>
#include <cstdint>
#include <iostream>

template <typename T = int64_t, T P = 998244353>
  requires requires(T a, T b) {
    requires std::default_initializable<T>;
    a + b;
    a - b;
    a % b;
  }
class mint_t {
public:
  T m_num{};
  mint_t() {}
  mint_t(T num) : m_num(num) {}
  mint_t operator+(const mint_t &rhs) const { return (m_num + rhs.m_num) % P; }
  mint_t operator-(const mint_t &rhs) const {
    return (((m_num - rhs.m_num) % P) + P) % P;
  }
  mint_t operator+=(const mint_t &rhs) {
    *this = *this + rhs;
    return *this;
  }
  mint_t operator-=(const mint_t &rhs) {
    *this = *this - rhs;
    return *this;
  }
  friend std::ostream &operator<<(std::ostream &output, const mint_t &num) {
    output << num.m_num;
    return output;
  }

  friend std::istream &operator>>(std::istream &input, mint_t &num) {
    input >> num.m_num;
    return input;
  }
};

#endif // MINT_HPP
