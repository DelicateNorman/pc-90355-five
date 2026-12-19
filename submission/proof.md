# Five bubble monopoles are identifiable

**Xinglang Zhang** (Independent Researcher) and **Zhiqing Cui** (HKUST)\
Equal contributions. Physics Commons PC-90355. 19 December 2026.

## 1. Statement

**Theorem.** In the experiment of [#3279][issue], equality of the complex orientation-averaged forward amplitude on the stated open interval implies congruence of the five centers, allowing reflections and a relabeling. No general-position or arithmetic hypothesis is required.

This gives the missing case between the uniqueness result for at most four centers and the six-center ambiguity in the [proposal][prior], so the first ambiguous size in this model is **six**.

We use a computer-assisted proof over **all** positive edge assignments, with no need to test the triangle inequalities or realizability. The finite part uses two pieces of information for each characteristic coefficient: the ordinary path lengths and the lengths obtained by reversing the sign of one traversal. Their weights need only obey a sign test. Treating the different distances as algebraically independent in the measured signal would not suffice.

The new step is to cover all possible equalities among these lengths by a recursion on *linear subspaces*, starting before one even specifies which edges have equal lengths. Two independent programs complete the cover. The paper gives the reduction, a small algorithm to reproduce the proof, the arithmetic bounds and the outcomes. The data are exact; no assertion about stability or reconstruction from noisy samples is made.

[issue]: https://github.com/OpenRSI-Foundation/physics-commons/issues/3279
[prior]: https://github.com/DelicateNorman/five-bubble-scattering/blob/56cf4f75653dc6bd976d461eb46aaa61147e2711/proof.md


## 2. Recovering two exponential polynomials

We recall the reduction of [1, §2] to specify exactly what the computer proof can use. The question fixes $k_0=1/100$, $h=(k_0/k)^2-1-ik$, and the hollow matrix $G$ with entries $G_{uv}(k)=\exp(ikd_{uv})/d_{uv}$ off the diagonal. Here $d_{uv}>2$ in radius units. The mean of $vv^*$ for $v_j=\exp(ik\nu\cdot x_j)$ over uniform directions $\nu$ is the matrix
$$
 J(k)=I+\frac{G(k)-G(-k)}{2ik};
$$
indeed a projection of a uniform direction onto a unit vector is uniform on $[-1,1]$. Thus the measured complex quantity is
$$
                  F(k)=\operatorname{tr}(J(k)(hI-G(k))^{-1}).
$$
This is the lossless scalar model of the question; compare the point-scatterer and optical-theorem conventions of [2].

For real $k>0$ the inverse exists. A null vector for the Gram average $J$ would give a linear relation among the plane waves on the whole sphere by continuity. Choose orthogonal real unit vectors $u,w$ with the projections $w\cdot x_j$ distinct. Continue the relation on $u\cos s+w\sin s$ from real $s$ to $s=it$. As $t\to+\infty$, dividing by the exponential for the smallest projection shows its coefficient vanishes. Repeat. Hence $J$ is positive definite, and the imaginary Hermitian part of $hI-G$ equals $-kJ$.

With an independent variable $z$, write
$$
   D(z;k)=\det(zI-G(k)),\qquad
   L(z;k)=\operatorname{tr}\big(\operatorname{adj}(zI-G(k))[G(k)-G(-k)]\big).
$$
The observable equals $(D_z+tL/2)/D$ evaluated at $z=h(k)$, $t=1/(ik)$. In the cross product for two configurations, group terms by equal **real** frequency $s$. Each term is
$$
             e^{iks}\big(A_s(h(k))+t B_s(h(k))/2\big),
$$
where $A_s,B_s$ are polynomials from $D_{1,z}D_2-D_{2,z}D_1$ and $L_1D_2-L_2D_1$, respectively. Distinct exponentials are independent over rational functions of $k$: clear denominators and, to isolate any frequency, apply powers of $\partial_k-is'$ killing all other polynomial-exponential terms. These operators are injective on polynomials times the retained exponential. An identity on the given open interval suffices.

Now $h=-k_0^2t^2-1-1/t$. The highest powers at infinity in $A_s(h)$ and $tB_s(h)$ have opposite parity when both are nonzero. Therefore each $A_s$ and each $B_s$ vanishes identically. The logarithmic derivatives in $z$ are equal, so monicity gives $D_1=D_2$, and then $L_1=L_2$.

In particular the second characteristic coefficient gives
$$
             -\sum_{u<v} e^{2ikd_{uv}}/d_{uv}^2 .
$$
This recovers the entire distance multiset, **including multiplicities**. The remaining question is how the ten values are assigned to edges.


## 3. A necessary sign condition at every stage

Number the ten edges of $K_5$ from 0 through 9 in lexicographic order on the unordered pairs of vertices $0,\ldots,4$. Write $r_i$ for the length on edge $i$ of the first graph. In the second it is $r_{p(i)}$ for some permutation $p$ of the ten indices. This parametrizes every pair with the same multiset, not necessarily uniquely. Throughout, **the ten variables may coincide**.

Suppose some equalities among the $r_i$ are known. Use a single variable $X_j$ for each known block of equal edges (isolated edges included). Denote the block lengths by $b_j$. Additional equalities may still occur. In both hollow matrices put the appropriate $X_j$ on each edge. For $d=3,4,5$ let
$$
                    P_d(X)=\sum_\alpha c_\alpha X^\alpha
$$
be the difference of their formal characteristic coefficients at $z^{5-d}$, after collecting like monomials. Each $\alpha$ has nonnegative entries summing to $d$. By §2,
$$
 P_d(X)=0,\qquad
       \sum_j Y_j\,\partial_j P_d(X)=0,\qquad
 X_j=\frac{e^{ikb_j}}{b_j},\quad Y_j=\frac{e^{-ikb_j}}{b_j}.                 \tag{1}
$$
Indeed, $L$ is minus the derivative of $D$ along $X-Y$, and the derivative along $X$ on a homogeneous coefficient is $d$ times that coefficient. Identifying edge variables within a block is legitimate for the derivative: all their directions are identical. This also explains why one can collect the monomials *afresh* whenever more equalities are imposed.


Each nonzero coefficient contributes to two separate lists:

| List | Frequency vector | Amplitude |
|:---|:---|:---|
| Ordinary | $\alpha$ | $c_\alpha b^{-\alpha}$ |
| Marked, once for each $j$ with $\alpha_j>0$ | $\alpha-2e_j$ | $c_\alpha\alpha_j b^{-\alpha}$ |

A vector $u$ denotes frequency $u\cdot b$. The multiplier $\alpha_j$ is positive, so a multiplicity of identical marks needs only one entry for the sign test. Keep different contributions, including any that happen to have the same marked vector. There are six lists, two for each degree; do not match between lists.

**Necessary test.** Every term of each list must have a term of the opposite sign in that list with the same numerical frequency. This follows by exponential independence in (1) and positivity of the lengths. It requires neither term-by-term cancellation nor equality of the magnitudes of two matched terms. A failure rules out a pair; passing the test is never used as a proof of equal observations.


## 4. Permutations and a sound induction

Let $\Gamma$ be the group of 120 edge permutations induced by vertex permutations. We identify $p$ with all
$$
                     g p h,\quad (g p h)^{-1},\qquad g,h\in\Gamma.            \tag{2}
$$
This is exactly relabeling either graph and possibly exchanging the two. For example reindexing the first assignment by $g^{-1}$ and the second by $h$ gives comparison with $gph$, and exchanging assignments uses $p^{-1}$ with the second length vector now first. These moves preserve the question of whether the data force congruence for every positive vector.

There are **184** classes. To make an ordered list, scan permutations lexicographically, keeping the first unseen permutation and marking its entire class (2). Sort the representatives stably by the number of nonzero degree-three monomials in the difference with all indices separate. The order is only for efficiency. Both programs check coverage of all $10!$ permutations; the second also checks that the classes are disjoint.

Prove the assertion for representatives in this order, including identity as number zero. For a given representative flag a pair of labels $i,j$ if
$$
                   (i\ j)\, p\quad\text{belongs to an earlier class}.           \tag{3}
$$
At any stage forcing $r_i=r_j$ for a flagged pair, the second matrix is unchanged by this swap, and the **already proved** implication for that earlier class applies. The current branch is therefore finished. This is induction on a strictly decreasing index, not an assumption that an arbitrary equality eliminates a case. One cannot in general swap two different lengths this way. The programs do not require strict inequalities on unflagged pairs, or even on the flagged pairs when exploring a larger space.

## 5. Covering linear subspaces

Every list separately has constant coordinate sum ($d$ or $d-2$). Thus all frequency matches within it impose *homogeneous differences* unchanged by a common length shift. The same holds for equal-edge tests. We keep a space in the form
$$
          r_i=c+A_i v,\qquad v\in\mathbb R^s,\quad i=0,\ldots,9,              \tag{4}
$$
with row vectors $A_i$. At the root take $s=9$, $A_9=0$ and $A_0,\ldots,A_8$ the standard basis. In particular (4) does not require the actual length $r_9$ to be zero. The free shift $c$ is not discarded in the physical weights; it merely drops out of every *comparison of frequencies*. We need only consider assignments with positive actual lengths.

For the current space, identify labels whose rows coincide. For a list term with vector $u$ the restricted row $uA$ uses the common row of each block. We say it is **covered on the space** if there is an opposite term with identical restricted row. This definition concerns the whole linear space, not just one unknown point in it.

### Recursive certificate rule

1. If $s=0$ all edges are equal. Stop. Also stop if some forced equality is flagged by (3).
2. Build the six lists with the current forced equalities. If all are empty, exhibit a vertex permutation identifying the two block assignments. This witness is checked by looping over $\Gamma$: with $C(i)$ the block of label $i$, require $C(i)=C(p(g(i)))$ for every $i$ for at least one $g\in\Gamma$. If none works, report failure. Formal separation from the earlier proposal is **not** needed.
3. Find a term not covered on the space. If the lists are nonempty and no such term exists, report failure: the method has not settled this space.
4. For such a term $u$, take the nonzero rows $h=(u-w)A$ over all opposite terms $w$ of that list. For each distinct kernel $\ker h$, restrict (4) to $hv=0$ and recurse. An empty collection rules out the branch. At $s=1$ a restriction can only give $v=0$, hence the two assignments agree.

The order of lists and the choice of uncovered term are immaterial. Duplicate kernels may be recognized by exact proportionality. No cache of conclusions about a space is keyed just by its edge partition: it is only the *formal lists* that depend on the partition alone.

**Proof of the rule.** Any assignment with equal data must satisfy §3 at the current node, even if the actual assignment has further coincidences. For the chosen uncovered term this requires at least one of the hyperplane equations in step 4. Each drops the dimension by one. Overlaps are harmless. The base cases have actual relabelings or use (3). Hence by induction on dimension, within the induction on the representative, success at the root proves the desired implication for all its positive real assignments. In particular there is no discretization of the ten distances.


### Last two dimensions

At $s=2$, an uncovered term gives a finite union of lines through the origin. For **each** uncovered term in that same list the union must contain the solution. Thus we may intersect the lists of candidate lines, keeping the origin implicitly as always congruent. Two different lines intersect only there. Equivalently, on each candidate line evaluate every term of the current list at any nonzero generator of that line; the positive and negative supports must coincide. Even if a line forces new equalities, this necessary test of the parent list is still valid. On surviving lines recurse with the new partition.

For example, an uncovered triangle $(i,j,k)$ whose opposite candidates are $(i,j,l)$ and $(i,m,n)$ would impose
$$
            r_k=r_l\qquad\text{or}\qquad r_j+r_k=r_m+r_n .
$$
The first alternative can merge two colors; the second can leave all ten colors separate. Both are taken unless already disposed of. At no stage do we assume that equal perimeters identify the individual sides.


## 6. Exact arithmetic and independent implementations

### Integer implementation

`submission/prove.cpp` expands $\det(zI-A)$ by all 120 permutations of the vertices. A permutation moving $d$ vertices contributes its sign times $(-1)^d$, with one factor for each moved vertex. Degrees zero through two cancel from the start. Subtract the two tables and then combine exponents within the blocks at each node. The program chooses the smallest label of each block. It scans degrees in increasing order and tries the ordinary list before the marked list at each degree.


For a nonzero restriction row $h$ choose its first nonzero position $j$. The new columns, indexed by $k\ne j$, are
$$
               A'_{ik}=\frac{h_j A_{ik}-h_k A_{ij}}{D},                      \tag{5}
$$
where $D$ is the preceding pivot, initially one. The new denominator for the next step is $h_j$. Indeed $h_j e_k-h_k e_j$ is a member of a basis for the kernel, and these $s-1$ vectors span it. Division rescales the coordinates without changing the space. The program tests exact divisibility and requires each new entry to have absolute value below $10^8$ before storage.

One can also see integrality by bordered minors. Keep the independent equations in original coordinates modulo translation and take their pivot columns in selection order. After $m$ steps the pivot denominator is the determinant of that $m$-square block. The projection of an original row onto any unused column is the bordered determinant adding the row and that column last. At $m=0$ these are the input entries. For the induction take the Schur complement of the old pivot block in the doubly bordered matrix: its remaining two-by-two determinant gives precisely (5), with the new restriction row added before the row being projected. For $A_i$ the original row is a coordinate vector or zero. When a block is merged use its representative coordinate to lift a frequency vector back to ten labels.

For explicit machine bounds, all stored coordinates have magnitude below $10^8$. Any list row is a signed sum of at most five such rows, including a mark counted as one negative traversal with the other traversals positive. Differences have magnitude below $10^9$. These bounds fit signed 32-bit integers. Proportionality tests and (5) use signed 64-bit products, with even the difference of two products bounded by $2\cdot10^{18}$. The signed coefficients from two permutation tables have absolute value at most 240. The number of distinct monomials for one graph at degrees three, four and five is at most $10,30,22$, respectively, by the cycle counts below. Thus the largest marked list for both together has at most $\max(60,240,220)=240$ entries. The recursion has depth at most nine. Keep assertions enabled; the source rejects builds defining `NDEBUG`.

### Independent finite-field replay

`submission/replay.cpp` reads **only the permutations** from the first output, checks each is a permutation, and generates (2) from each. It checks disjointness and full coverage by an inversion-vector index counting larger entries to the left. In contrast the first program uses the lexicographic index counting smaller entries to the right. For (3) the second implementation swaps positions in $p^{-1}$, which is equivalent because inversion is included in (2).

It rebuilds the coefficients **directly on the merged graphs** by the undirected cycles below, using the largest label of each block. A nontrivial cycle contributes a minus sign, and each cycle of length at least three has two orientations.

| Degree | Cover of the moved vertices | Count per graph | Coefficient |
|---:|:---|---:|---:|
| 3 | triangle | 10 | $-2$ |
| 4 | two disjoint edges, each twice | 15 | $1$ |
| 4 | quadrilateral | 15 | $-2$ |
| 5 | triangle and its complementary edge twice | 10 | $2$ |
| 5 | pentagon | 12 | $-2$ |

Each long cycle starts at its smallest vertex and its second vertex is smaller than its last; unused vertices are sorted. In a pair of transpositions each pair is ordered and the smaller first endpoint comes first. The program takes negative terms first, uses (4) with label 0 as the zero row, and chooses the **last** nonzero pivot. Instead of intersecting line lists it checks the two supports at a generator.


The field is $\mathbb F_p$ for $p=2147483647$ (primality checked by trial division). Use the numerator of (5) with no division. This is **not** the assumption that the actual real lengths can be distinguished by their residues. We use the field only to make linear dependence tests on small integer *equations*.

Specifically, each original comparison row is the difference of two vectors of $\ell^1$ norm at most five, hence has Euclidean norm at most ten. The same bound holds for edge equalities. Dropping one coordinate for translation cannot increase it. Every square minor of a collection of such rows in nine columns has absolute value at most $10^9<p$ by Hadamard. Therefore the ranks are identical in characteristic zero and modulo $p$. This applies as well when one or two prospective equations are appended. A projected row is zero exactly when adjoining the original equation does not increase rank. Two nonzero projected rows are proportional exactly when adjoining both raises rank by just one. The line-support test at $s=2$ uses this same criterion. Thus **all** zero, coincidence and proportionality decisions lift. No amplitudes or signs are evaluated in the finite field. The field arithmetic uses unsigned 32-bit sums below $2p$, and 64-bit cross products evaluated as $(ab+p^2-cd)\bmod p$, with intermediate values below $2p^2$.

## 7. Finite outcomes

The accompanying programs, with commands in the reproduction guide, both terminate successfully. The full per-representative counts are in `cover.csv` and `replay.csv`. Here a call is one visit in §5, including a terminal visit. These are **not** counts of disjoint sets of configurations.

| Outcome | Integer cover | Modular replay |
|:---|---:|---:|
| Representatives | 184 | 184 |
| Calls | 287,297,959 | 302,639,867 |
| Disposed of by (3) | 154,767,965 | 159,589,429 |
| Direct congruence | 147,187 | 145,993 |
| Unresolved | 0 | 0 |

The other calls either branch or exclude all nonconstant solutions by the sign condition. The second program records $142\,762\,703$, $141\,529$ and $213$ selections of an uncovered term at degrees three, four and five respectively. Different call counts are expected since the term order, coordinates and branch choices differ. No call uses a numerical tolerance, a depth cutoff short of exhausting the dimension, or a genericity assumption.


**Conclusion.** The exact cover proves that for every assignment with equal observations some vertex permutation identifies every distance. For a distance matrix $D_0$ the centered Gram matrix is
$$
       -\tfrac12 C(D_0^{\circ2})C,\qquad C=I-\mathbf1\mathbf1^T/5.
$$
Thus after relabeling the two centered point sets have the same Gram matrix. The linear isometry of their spans matching their vectors extends to an orthogonal map of $\mathbb R^3$, also for deficient rank. Restoring the two centroids gives the asserted congruence. The reverse implication follows by the sphere average or directly from §2. $\square$


## 8. What the sign test does and does not say

For a diagnostic on abstract length assignments take, in the edge order of §3,
$$
 r=(15,11,9,13,10,12,10,12,14,14),\qquad
 (p(0),\ldots,p(9))=(0,1,2,3,4,5,7,8,6,9).
$$
This example came from stopping the sign test at degree four for representative 9. Merge equal lengths first. In both lists at degrees three and four, the two signs have identical frequency supports. At degree five each list has six frequencies in the symmetric difference of the supports. Direct rational weighting already distinguishes the pair at degree three. These facts can coexist because the cover uses a **necessary** condition. No Euclidean realization of this diagnostic is needed or asserted.

The tests also check a relabeling with identical formal data, reject an incomplete list of representatives, a duplicated class and an invalid permutation, and recheck the earlier six-point obstruction. These controls are not inputs to the two proofs.

### The first ambiguous size

For context, [1, §§3–4] covers smaller sizes and supplies the following six-point example. Before scaling everything by four, take the three unit-radius points at angles $0,2\pi/3,4\pi/3$ in the horizontal plane, then
$$
  P=(\sqrt3,1,1),\qquad Q=(-\sqrt3,1,-1),\qquad A_\pm=(0,0,\pm3),
$$
choosing one sign in each cluster. All scaled distances exceed two. The triangle edges of unscaled squared length 3 identify that triangle; three distances of squared length 10 identify the axial point. Its two other distances are exchanged, so a congruence would have to exchange $P,Q$. Their distance lists on the triangle are related by a nontrivial cyclic shift of three distinct entries. No permutation can exchange them in both directions.

In the formal determinant, eliminate the triangle block of $zI-G$ over rational functions. Its inverse is a linear combination of $I$ and the all-ones matrix. The correction to the remaining block is invariant under swapping $P,Q$: their triangle columns are permutations of one another and the axial column is constant. The original remaining blocks are exchanged by that swap, giving the same formal determinant in the distance variables. Its directional derivative in §3 is then also identical, so the two observations agree. Together with [1] for at most four points and the present theorem, this establishes the first ambiguous size.

### Scope relative to earlier results

O'Hara [3, Theorems 3.2–3.3] proves reconstruction for 3-generic metric spaces and for all metric spaces up to four points in a related similarity-spectrum problem. The present comparison uses the marked lists available from the averaged resolvent as well as the ordinary ones. It should not be read as establishing a five-point theorem for the unmarked similarity spectrum alone. No directional data are assumed here.

## References

1. X. Zhang and Z. Cui, [PC-90355, proposal #3279][issue] and [Can five bubbles hide their geometry?][prior], 18 December 2026. The reduction in §2 and the six-point example predate this solution.
2. F. Schäfer, F. Eckert and T. Wellens, [Cooperative scattering of scalar waves by optimized configurations of point scatterers](https://arxiv.org/pdf/1706.06772v1), (6)–(13), for the model conventions.
3. J. O'Hara, [Distinguishing finite metric spaces via similarity spectra](https://arxiv.org/pdf/2502.08980v7), Theorems 3.2–3.3.
