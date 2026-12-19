// Exact finite proof for PC-90355. No input tables or geometric tolerances.
#ifdef NDEBUG
#error Assertions must be enabled
#endif
#include <bits/stdc++.h>
using namespace std;
using W = array<int, 10>;
using ll = long long;
int permid[3628800];
int eid[5][5];
W id;
vector<W> group, reps;
int number(const W &p) {
  unsigned m = 0;
  int k = 0;
  for (int i = 0; i < 10; i++) {
    k = k * (10 - i) + p[i] - __builtin_popcount(m & ((1u << p[i]) - 1));
    m |= 1u << p[i];
  }
  return k;
}
struct Word {
  int deg, coef;
  W ex;
};
vector<Word> cycle;
void init() {
  iota(id.begin(), id.end(), 0);
  int k = 0;
  for (int i = 0; i < 5; i++)
    for (int j = i + 1; j < 5; j++)
      eid[i][j] = eid[j][i] = k++;
  W p = id;
  do {
    W r = {}, v = {};
    int d = 0, sg = 1;
    for (int i = 0; i < 5; i++) {
      if (p[i] != i) {
        d++;
        v[eid[i][p[i]]]++;
        sg = -sg;
      }
      for (int j = i + 1; j < 5; j++) {
        if (p[i] > p[j])
          sg = -sg;
        r[eid[i][j]] = eid[p[i]][p[j]];
      }
    }
    group.push_back(r);
    if (d >= 3)
      cycle.push_back({d, sg, v});
  } while (next_permutation(p.begin(), p.begin() + 5));
  vector<char> used(3628800);
  do {
    if (used[number(p)])
      continue;
    reps.push_back(p);
    for (auto &l : group)
      for (auto &r : group) {
        W q, t;
        for (int i = 0; i < 10; i++) {
          q[i] = l[p[r[i]]];
          t[q[i]] = i;
        }
        used[number(q)] = used[number(t)] = true;
        permid[number(q)] = permid[number(t)] = reps.size() - 1;
      }
  } while (next_permutation(p.begin(), p.end()));
  assert(count(used.begin(), used.end(), true) == 3628800);
}
struct Pair {
  W p;
  vector<Word> D[6];
  Pair(W q) : p(q) {
    map<W, int> w;
    for (auto &e : cycle) {
      W z;
      for (int i = 0; i < 10; i++)
        z[p[i]] = e.ex[i];
      w[e.ex] += e.coef;
      w[z] -= e.coef;
    }
    for (auto &[mon, c] : w)
      if (c) {
        int d = accumulate(mon.begin(), mon.end(), 0);
        D[d].push_back({d, c, mon});
      }
  }
};
struct Space {
  // rows are integer coordinates of each length modulo the common translation
  W a[10];
  int d;
  int den;
  Space(bool identity = false) {
    if (identity) {
      d = 9;
      den = 1;
      for (int i = 0; i < 10; i++) {
        a[i] = {};
        a[i][i] = 1;
      }
      a[9][9] = 0;
    }
  }
  W project(const W &v) const {
    W x = {};
    for (int i = 0; i < 10; i++)
      if (v[i])
        for (int j = 0; j < d; j++)
          x[j] += v[i] * a[i][j];
    return x;
  }
  Space child(const W &h) const {
    int j = 0;
    while (j < d && !h[j])
      j++;
    assert(j < d);
    Space b;
    b.d = d - 1;
    b.den = h[j];
    for (int i = 0; i < 10; i++) {
      b.a[i] = {};
      for (int k = 0; k < d; k++)
        if (k != j) {
          ll t = ll(h[j]) * a[i][k] - ll(h[k]) * a[i][j];
          assert(t % den == 0 && abs(t / den) < 100000000);
          b.a[i][k - (k > j)] = t / den;
        }
    }
    return b;
  }
  W colors() const {
    W c = id;
    for (int i = 0; i < 10; i++)
      for (int j = 0; j < i; j++)
        if (a[i] == a[j]) {
          c[i] = j;
          break;
        }
    return c;
  }
};

struct Mono {
  int pos[5], n = 0, neg = -1;
  Mono(W v) {
    for (int i = 0; i < 10; i++) {
      if (v[i] < 0) {
        assert(neg < 0 && v[i] == -1);
        neg = i;
      }
      for (int j = 0; j < v[i]; j++) {
        assert(n < 5);
        pos[n++] = i;
      }
    }
  }
  W eval(const Space &S) const {
    assert(n > 0);
    W r = S.a[pos[0]];
    for (int i = 1; i < n; i++)
      for (int j = 0; j < 10; j++)
        r[j] += S.a[pos[i]][j];
    if (neg >= 0)
      for (int j = 0; j < 10; j++)
        r[j] -= S.a[neg][j];
    return r;
  }
};
struct test {
  vector<Mono> t[2];
  void insert(W v, int c) { t[c < 0].push_back(v); }
};
struct Cases {
  W colors;
  vector<test> tests;
  Cases(const Pair &P, W c) : colors(c) {
    for (int l = 3; l <= 5; l++) {
      map<W, int> sum;
      for (auto &m : P.D[l]) {
        W v = {};
        for (int k = 0; k < 10; k++)
          v[c[k]] += m.ex[k];
        sum[v] += m.coef;
      }
      test f, g;
      for (auto [w, n] : sum)
        if (n) {
          f.insert(w, n);
          for (int j = 0; j < 10; j++)
            if (w[j]) {
              auto q = w;
              q[j] -= 2;
              g.insert(q, n);
            }
        }
      if (f.t[0].size() + f.t[1].size()) {
        tests.push_back(f);
        tests.push_back(g);
      }
    }
    if (!tests.size()) {
      bool congr = false;
      for (auto &g : group) {
        bool good = true;
        for (int i = 0; i < 10; i++)
          if (c[i] != c[P.p[g[i]]]) {
            good = false;
            break;
          }
        if (good)
          congr = true;
      }
      assert(congr);
    }
  }
};
W diff(const W &a, const W &b) {
  W v;
  for (int i = 0; i < 10; i++)
    v[i] = a[i] - b[i];
  return v;
}

int ord[184], ix[184];
int rep;
ll nodes[11], pruned, live, congr;
int printed;
bool forbidden[10][10];
map<W, Cases> cache;
const Cases &get(const Pair &P, W col) {
  auto it = cache.find(col);
  if (it != cache.end())
    return it->second;
  return cache.emplace(col, Cases(P, col)).first->second;
}
bool parallel(const W &v, const W &b, int d) {
  int i = 0;
  while (i < d && !v[i])
    i++;
  assert(i < d);
  if (!b[i])
    return false;
  for (int k = 0; k < d; k++)
    if (ll(v[k]) * b[i] != ll(b[k]) * v[i])
      return false;
  return true;
}
// If d==2, each candidate has just one remaining coordinate.
struct Ray {
  int x, y;
  bool same(int a, int b) const { return ll(x) * b == ll(y) * a; }
};
void visit(const Pair &P, const Space &S) {
  int d = S.d;
  nodes[d]++;
  if (!d) {
    congr++;
    return;
  }
  W colors = id;

  for (int i = 1; i < 10; i++)
    for (int j = 0; j < i; j++) {
      if (S.a[i][0] == S.a[j][0] && S.a[i] == S.a[j]) {
        if (forbidden[j][i]) {
          pruned++;
          return;
        }
        if (colors[i] == i) {
          colors[i] = j;
        }
      }
    }

  auto &T = get(P, colors);
  if (T.tests.empty()) {
    congr++;
    return;
  }
  int nalt = 0;
  Ray rays[240];
  for (auto &t : T.tests) {
    if (nalt)
      break;
    W z[2][240];
    int n[2] = {(int)t.t[0].size(), (int)t.t[1].size()};
    assert(n[0] <= 240 && n[1] <= 240);
    for (int s = 0; s < 2; s++)
      for (int i = 0; i < n[s]; i++)
        z[s][i] = t.t[s][i].eval(S);
    for (int s = 0; s < 2; s++)
      for (int i = 0; i < n[s]; i++) {
        auto &u = z[s][i];
        const auto &L = z[1 - s];
        int len = n[1 - s];
        bool ok = false;
        for (int j = 0; j < len; j++)
          if (u[0] == L[j][0] && u == L[j]) {
            ok = true;
            break;
          }
        if (ok)
          continue;
        if (d == 1 || !len)
          return;
        if (d >= 3) {
          W a[240];
          int k = 0;
          for (int j = 0; j < len; j++) {
            W v = diff(u, L[j]);
            bool repeat = false;
            for (int h = 0; h < k; h++)
              if (parallel(v, a[h], d)) {
                repeat = true;
                break;
              }
            if (repeat)
              continue;
            a[k++] = v;
            visit(P, S.child(v));
          }
          return;
        }
        if (!nalt) {
          for (int j = 0; j < len; j++) {
            int x = u[0] - L[j][0], y = u[1] - L[j][1], v = 0;
            while (v < nalt && !rays[v].same(x, y))
              v++;
            if (v == nalt)
              rays[nalt++] = {x, y};
          }
        } else {
          int k = 0;
          for (int v = 0; v < nalt; v++)
            for (int j = 0; j < len; j++) {
              if (rays[v].same(u[0] - L[j][0], u[1] - L[j][1])) {
                rays[k++] = rays[v];
                break;
              }
            }
          nalt = k;
          if (!k)
            return;
        }
      }
  }
  if (!nalt) {
    if (printed++ < 2) {
      cout << "candidate " << rep << " " << S.d << ": ";
      for (auto &v : S.a) {
        for (int k = 0; k < S.d; k++)
          cout << v[k] << ",";
        cout << " ";
      }
      cout << endl;
    }
    live++;
    return;
  }
  for (int j = 0; j < nalt; j++) {
    W v = {rays[j].x, rays[j].y};
    visit(P, S.child(v));
  }
}
int main() {
  init();
  assert(reps.size() == 184);
  iota(ix, ix + 184, 0);
  stable_sort(ix, ix + 184, [](int a, int b) {
    return Pair(reps[a]).D[3].size() < Pair(reps[b]).D[3].size();
  });
  for (int j = 0; j < 184; j++)
    ord[ix[j]] = j;
  ll total = 0, skips = 0;
  cout << "index,permutation,forbidden,partitions,congruent,induction,d9,d8,d7,"
          "d6,d5,d4,d3,d2,d1,d0"
       << endl;
  for (rep = 0; rep < 184; rep++) {
    int no = ix[rep];
    Pair P(reps[no]);
    cache.clear();
    fill(nodes, nodes + 11, 0ll);
    pruned = live = congr = printed = 0;
    int f = 0;
    for (int i = 0; i < 10; i++)
      for (int j = i + 1; j < 10; j++) {
        W w = P.p;
        for (int &u : w)
          if (u == i)
            u = j;
          else if (u == j)
            u = i;
        forbidden[i][j] = ord[permid[number(w)]] < rep;
        f += forbidden[i][j];
      }

    visit(P, Space(true));
    assert(!live);
    cout << rep << ",";
    for (int i : P.p)
      cout << i;
    cout << "," << f << "," << cache.size() << "," << congr << "," << pruned;
    for (int j = 9; j >= 0; j--) {
      cout << "," << nodes[j];
      total += nodes[j];
    }
    skips += pruned;
    cout << endl;
  }
  cerr << "184 representatives. " << total << " calls. " << skips
       << " inductive cuts. No unresolved node.\n";
}
