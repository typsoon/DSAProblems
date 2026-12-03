#include <bits/stdc++.h>
using namespace std;

const double epsilon = 1e-9;

class SquareMatrix {
  vector<vector<double>> matrix;

public:
  SquareMatrix(vector<vector<double>> &matrix) { this->matrix = matrix; }

  SquareMatrix(int n) {
    this->matrix = vector<vector<double>>(n, vector<double>(n));
  }

  vector<double> &operator[](int i) { return matrix[i]; }

  SquareMatrix transpose() {
    int n = matrix.size();

    SquareMatrix other(n);

    for (int i = 0; i < n; ++i) {
      for (int j = 0; j <= i; ++j) {
        other[i][j] = matrix[j][i];
        other[j][i] = matrix[i][j];
      }
    }
    return other;
  }

  void print() {
    for (auto &a : matrix) {
      for (auto &b : a) {
        cout << setw(10) << setprecision(3) << fixed << b;
      }
      cout << '\n';
    }
  }
};

SquareMatrix operator*(SquareMatrix &matrix, SquareMatrix &other) {
  int n = matrix[0].size();

  SquareMatrix result(n);

  for (int i = 0; i < n; ++i) {
    for (int k = 0; k < n; ++k) {
      for (int j = 0; j < n; ++j) {
        result[i][j] += matrix[i][k] * other[k][j];
      }
    }
  }

  return result;
}

double dot_product(vector<double> &a, vector<double> &b) {
  double res = 0;
  int len = a.size();

  for (int i = 0; i < len; ++i) {
    res += a[i] * b[i];
  }

  return res;
}

void update_vector(vector<double> &vec, vector<double> &orthogonal, double &c) {
  int len = vec.size();

  for (int i = 0; i < len; ++i) {
    vec[i] -= c * orthogonal[i];
  }
}

double normalize(vector<double> &vec, vector<double> &normalized) {
  double norm = 0;
  for (auto &v : vec) {
    norm += v * v;
  }

  if (norm != 0) {

    norm = sqrt(norm);

    int len = vec.size();
    for (int i = 0; i < len; ++i) {
      normalized[i] = vec[i] / norm;
    }
  }

  return norm;
}

void QR_decomposition(SquareMatrix &matrix, SquareMatrix &Q, SquareMatrix &R) {
  int n = matrix[0].size();

  SquareMatrix A = matrix.transpose();

  for (int i = 0; i < n; ++i) {
    auto q = vector<double>(n);
    auto norm = normalize(A[i], q);

    if (norm != 0) {
      for (int j = i + 1; j < n; ++j) {
        double c = dot_product(A[j], q);
        R[i][j] = c;
        update_vector(A[j], q, c);
      }
      R[i][i] = norm;
    }

    for (int j = 0; j < n; ++j) {
      Q[j][i] = q[j];
    }
  }
}

bool check_convergence(SquareMatrix &matrix, double eps) {
  int n = matrix[0].size();

  double sum = 0;
  for (int i = 1; i < n; ++i) {
    for (int j = 0; j < i; ++j) {
      sum += matrix[i][j] * matrix[i][j];
    }
  }

  return sum < eps;
}

int main(int argc, char **argv) {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  int z;
  cin >> z;

  while (z--) {
    int n;
    cin >> n;

    vector<vector<double>> vectors(n, vector<double>(n));
    for (auto &vec : vectors) {
      for (auto &v : vec) {
        cin >> v;
      }
    }

    SquareMatrix matrix(vectors);

    int i = 0;
    while (true) {
      ++i;
      SquareMatrix Q(n), R(n);
      QR_decomposition(matrix, Q, R);

      if (check_convergence(matrix, epsilon)) {
        break;
      }

      matrix = R * Q;
    }

    for (int i = 0; i < n; ++i) {
      cout << setprecision(3) << fixed << matrix[i][i] << ' ';
    }
    cout << '\n';
  }
}
