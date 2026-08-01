#include <algorithm>
#include <cmath>
#include <complex>
#include <iostream>
#include <vector>

using ComplexDouble = std::complex<double>;
const double PI = std::acos(-1.0);

void fft(std::vector<ComplexDouble>& a, bool invert) {
  int n = a.size();
  if (n == 1) return;

  std::vector<ComplexDouble> a0(n / 2), a1(n / 2);
  for (int i = 0; 2 * i < n; i++) {
    a0[i] = a[2 * i];
    a1[i] = a[2 * i + 1];
  }
  fft(a0, invert);
  fft(a1, invert);

  double ang = 2 * PI / n * (invert ? -1 : 1);
  ComplexDouble w(1), wn(std::cos(ang), std::sin(ang));
  for (int i = 0; 2 * i < n; i++) {
    a[i] = a0[i] + w * a1[i];
    a[i + n / 2] = a0[i] - w * a1[i];
    if (invert) {
      a[i] /= 2;
      a[i + n / 2] /= 2;
    }
    w *= wn;
  }
}

std::vector<int> multiply(const std::vector<int>& a_coeffs,
                          const std::vector<int>& b_coeffs) {
  std::vector<ComplexDouble> fa(a_coeffs.begin(), a_coeffs.end());
  std::vector<ComplexDouble> fb(b_coeffs.begin(), b_coeffs.end());

  int n_fft_size = 1;

  while (n_fft_size < a_coeffs.size() + b_coeffs.size()) {
    n_fft_size <<= 1;
  }

  fa.resize(n_fft_size);
  fb.resize(n_fft_size);

  fft(fa, false);
  fft(fb, false);

  for (int i = 0; i < n_fft_size; i++) {
    fa[i] *= fb[i];
  }
  fft(fa, true);

  std::vector<int> result(n_fft_size);
  for (int i = 0; i < n_fft_size; i++) {
    result[i] = static_cast<int>(std::round(fa[i].real()));
  }
  return result;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n_degree_a, m_degree_b;
  std::cin >> n_degree_a;
  std::vector<int> a_poly_coeffs(n_degree_a + 1);
  for (int i = 0; i <= n_degree_a; i++) {
    std::cin >> a_poly_coeffs[i];
  }

  std::cin >> m_degree_b;
  std::vector<int> b_poly_coeffs(m_degree_b + 1);
  for (int i = 0; i <= m_degree_b; i++) {
    std::cin >> b_poly_coeffs[i];
  }

  std::vector<int> c_result_coeffs = multiply(a_poly_coeffs, b_poly_coeffs);

  int result_degree = n_degree_a + m_degree_b;

  while (c_result_coeffs.size() > 1 &&
         c_result_coeffs.size() > static_cast<size_t>(result_degree + 1) &&
         c_result_coeffs.back() == 0) {
    c_result_coeffs.pop_back();
  }

  if (c_result_coeffs.size() > static_cast<size_t>(result_degree + 1)) {
    c_result_coeffs.resize(result_degree + 1);
  }

  std::cout << result_degree;
  for (size_t i = 0; i < c_result_coeffs.size(); ++i) {
    if (i <= static_cast<size_t>(result_degree)) {
      std::cout << " " << c_result_coeffs[i];
    } else {
      break;
    }
  }
}