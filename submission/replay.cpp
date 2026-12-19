// Independent replay for the five-centre theorem using modular row spaces
// and undirected cycles. Input is just a proposed ORDERING of representatives.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <numeric>
#include <string>
#include <vector>
#ifdef NDEBUG
#error Use active assertions
#endif
using namespace std;
using Perm = array<int, 10>;
using State = vector<Perm>;
Perm identity;
State autos, order;
int rank10(Perm p) {
  int k = 0;
  for (int i = 9; i > 0; --i) {
    k *= i + 1;
    for (int j = 0; j < i; j++)
      k += p[j] > p[i];
  }
  return k;
}
Perm invert(const Perm &p) {
  Perm q;
  for (int i = 0; i < 10; i++)
    q[p[i]] = i;
  return q;
}
int edge(int x, int y) {
  if (x > y)
    swap(x, y);
  return 10 - (5 - x) * (4 - x) / 2 + y - x - 1;
}
vector<int> owner(3628800, -1);
void input() {
  iota(identity.begin(), identity.end(), 0);
  int v[] = {0, 1, 2, 3, 4};
  do {
    Perm p;
    for (int i = 0; i < 5; i++)
      for (int j = i + 1; j < 5; j++)
        p[edge(i, j)] = edge(v[i], v[j]);
    autos.push_back(p);
  } while (next_permutation(v, v + 5));
  string line;
  getline(cin, line);
  while (getline(cin, line)) {
    auto start = line.find(',');
    assert(start != string::npos);
    string w = line.substr(start + 1, 10);
    Perm p;
    for (int j = 0; j < 10; j++)
      p[j] = w.at(j) - '0';
    Perm sorted = p;
    sort(sorted.begin(), sorted.end());
    assert(sorted == identity);
    int n = order.size();
    order.push_back(p);
    for (auto &a : autos)
      for (auto &b : autos) {
        Perm q;
        for (int j = 0; j < 10; j++)
          q[j] = a[p[b[j]]];
        for (int code : {rank10(q), rank10(invert(q))}) {
          int &r = owner.at(code);
          assert(r < 0 || r == n);
          r = n;
        }
      }
  }
  assert(order.size() == 184 &&
         find(owner.begin(), owner.end(), -1) == owner.end());
}
// Each undirected k-cycle has two orientations and sign minus.
// Two transpositions have weight +1; a triangle and a transposition +2.
using Terms = map<string, int>;
void build(Terms &t, const Perm &label, int sign) {
  auto e = [&](int x, int y) { return char('0' + label[edge(x, y)]); };
  auto add = [&](string w, int k) {
    sort(w.begin(), w.end());
    t[w] += sign * k;
  };
  int v[] = {0, 1, 2, 3, 4};
  do {
    for (int n = 3; n <= 5; n++) {
      if (v[0] != *min_element(v, v + n) || v[1] > v[n - 1] ||
          !is_sorted(v + n, v + 5))
        continue;
      string w;
      for (int i = 0; i < n; i++)
        w += e(v[i], v[(i + 1) % n]);
      add(w, -2);
      if (n == 3)
        add(w + string(2, e(v[3], v[4])), 2);
    }
    if (v[0] < v[1] && v[0] < v[2] && v[2] < v[3])
      add(string(2, e(v[0], v[1])) + string(2, e(v[2], v[3])), 1);
  } while (next_permutation(v, v + 5));
}
using U = uint32_t;
using Long = uint64_t;
constexpr U mod = 2147483647;
using Vec = array<U, 9>;
using Rows = array<Vec, 10>;
inline U sub(U a, U b) { return a >= b ? a - b : a + mod - b; }
inline U sum(U a, U b) { return a + b < mod ? a + b : a + b - mod; }
inline U cross(U a, U b, U c, U d) {
  return (Long(a) * b + Long(mod) * mod - Long(c) * d) % mod;
}
struct Term {
  int n;
  int j[5] = {};
  bool marked;
  Term(string w, bool mark) : n(w.size()), marked(mark) {
    assert(n >= 3 && n <= 5);
    for (int i = 0; i < n; i++)
      j[i] = w[i] - '0';
  }
  // In a marked term the first occurrence is subtracted.
  Vec restrict_to(const Rows &B, int d) const {
    Vec v = {};
    for (int i = 0; i < d; i++)
      v[i] = marked ? sub(B[j[1]][i], B[j[0]][i]) : sum(B[j[1]][i], B[j[0]][i]);
    for (int h = 2; h < n; h++)
      for (int i = 0; i < d; i++)
        v[i] = sum(v[i], B[j[h]][i]);
    return v;
  }
};
using Lists = array<array<vector<Term>, 2>, 6>;
map<Perm, Lists> lookup;
bool forbid[10][10];
int row;
const Lists &setup(Perm c) {
  auto it = lookup.find(c);
  if (it != lookup.end())
    return it->second;
  Perm second;
  for (int i = 0; i < 10; i++)
    second[i] = c[order[row][i]];
  Terms t;
  build(t, c, 1);
  build(t, second, -1);
  auto &a = lookup[c];
  bool empty = true;
  for (auto &[w, z] : t)
    if (z) {
      empty = false;
      int idx = 2 * (w.size() - 3);
      a[idx][z > 0].emplace_back(w, false);
      for (int j = 0; j < int(w.size()); j++) {
        if (j && w[j] == w[j - 1])
          continue;
        string q = w;
        swap(q[0], q[j]);
        a[idx + 1][z > 0].emplace_back(q, true);
      }
    }
  if (empty) {
    bool found = false;
    for (auto &p : autos) {
      bool valid = true;
      for (int i = 0; i < 10; i++)
        if (second[i] != c[p[i]])
          valid = false;
      found |= valid;
    }
    assert(found);
  }
  return a;
}
Long calls, total;
Long tri, quad, quin, byOrder, eq;
bool parallel(const Vec &a, const Vec &b, int d) {
  int j = d - 1;
  while (j >= 0 && a[j] == 0)
    --j;
  assert(j >= 0);
  if (!b[j])
    return false;
  for (int i = 0; i < d; i++)
    if (cross(a[i], b[j], a[j], b[i]))
      return false;
  return true;
}
void run(int d, const Rows &B) {
  ++calls;
  Perm c = identity;
  for (int i = 0; i < 10; i++)
    for (int j = i + 1; j < 10; j++)
      if (B[i][0] == B[j][0] && B[i] == B[j]) {
        if (forbid[i][j]) {
          ++byOrder;
          return;
        }
        c[i] = j; // largest member of each block
      }
  const Lists &L = setup(c);
  bool empty = true;
  for (int k = 0; k < 6; k++) {
    int n[2] = {int(L[k][0].size()), int(L[k][1].size())};
    if (!n[0] && !n[1])
      continue;
    if (!n[0] || !n[1])
      return;
    empty = false;
    Vec v[2][240];
    for (int a = 0; a < 2; a++) {
      assert(n[a] <= 240);
      for (int j = 0; j < n[a]; j++)
        v[a][j] = L[k][a][j].restrict_to(B, d);
    }
    for (int a = 0; a < 2; a++)
      for (int j = n[a] - 1; j >= 0; j--) {
        auto &x = v[a][j];
        if (find(v[1 - a], v[1 - a] + n[1 - a], x) != v[1 - a] + n[1 - a])
          continue;
        if (k < 2)
          ++tri;
        else if (k < 4)
          ++quad;
        else
          ++quin;
        if (d == 1)
          return; // remaining homogeneous solution is all equal
        Vec old[240];
        int count = 0;
        for (int l = 0; l < n[1 - a]; l++) {
          Vec f = {};
          for (int i = 0; i < d; i++)
            f[i] = sub(x[i], v[1 - a][l][i]);
          int b = 0;
          while (b < count && !parallel(f, old[b], d))
            b++;
          if (b < count)
            continue;
          old[count++] = f;
          // Before recursive descent test both supports on a line.
          if (d == 2) {
            U r[2][240];
            for (int u = 0; u < 2; u++)
              for (int i = 0; i < n[u]; i++)
                r[u][i] = cross(f[1], v[u][i][0], f[0], v[u][i][1]);
            bool valid = true;
            for (int u = 0; u < 2 && valid; u++)
              for (int i = 0; i < n[u]; i++)
                if (find(r[1 - u], r[1 - u] + n[1 - u], r[u][i]) ==
                    r[1 - u] + n[1 - u]) {
                  valid = false;
                  break;
                }
            if (!valid)
              continue;
          }
          int pivot = d - 1;
          while (pivot >= 0 && !f[pivot])
            --pivot;
          assert(pivot >= 0);
          Rows C = {};
          for (int h = 0; h < 10; h++)
            for (int i = 0; i < d; i++)
              if (i != pivot) {
                C[h][i - (i > pivot)] =
                    cross(f[pivot], B[h][i], f[i], B[h][pivot]);
              }
          run(d - 1, C);
        }
        return;
      }
  }
  if (!empty) {
    cerr << "unresolved at representative " << row << ", dimension " << d
         << endl;
    exit(2);
  }
  ++eq;
}
int main() {
  for (U j = 2; Long(j) * j <= mod; ++j)
    assert(mod % j);
  input();
  cout << "index,calls,triangle,quadratic_pairs_or_squares,degree5,congruent,"
          "induction"
       << endl;
  for (row = 0; row < (int)order.size(); ++row) {
    lookup.clear();
    calls = tri = quad = quin = byOrder = eq = 0;
    Perm p = invert(order[row]);
    for (int i = 0; i < 10; i++)
      for (int j = i + 1; j < 10; j++) {
        swap(p[i], p[j]);
        forbid[i][j] = (owner.at(rank10(p)) < row);
        swap(p[i], p[j]);
      }
    Rows B = {};
    for (int i = 1; i < 10; i++)
      B[i][i - 1] = 1;
    run(9, B);
    cout << row << "," << calls << "," << tri << "," << quad << "," << quin
         << "," << eq << "," << byOrder << endl;
    total += calls;
  }
  cerr << "Independent modular cover: " << total
       << " calls, no unresolved node.\n";
}
