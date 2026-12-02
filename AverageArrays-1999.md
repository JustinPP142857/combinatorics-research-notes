# Three sides of length three force a repeat in an average array

Published by **JustinPP142857** · December 2, 2026. OpenAI Codex assisted with the mathematical derivation and preparation of this note.

Can one fill a $3\times3\times3$ box with distinct positive integers so that every entry except the smallest and largest is the average of its neighbors? The answer is **no**. The same obstruction applies to any rectangular array with at least three sides of length three, even if real entries are allowed.

Erich Friedman's March 1999 *Math Magic* column asked about average arrays in higher dimensions. It reported Brendan Owen's computations and identified the diagonal-adjacency family $C_x^*(\ldots,3,3,3)$ as an apparent nonexistence case. The theorem below proves nonexistence for that entire family and also for face adjacency. Friedman's other questions include determining minimum possible largest entries in dimensions where arrays do exist. Those questions have a different scope. The authorship of the earliest proof of this nonexistence result has not been established. [Original column, including the data and the higher-dimensional question](https://erich-friedman.github.io/mathmagic/0399.html)

## The result

Write $S=\{-1,0,1\}^3$ and let $W$ be a product of any number of finite integer intervals of positive lengths. An empty product gives a single point, so $S\times W$ includes the ordinary $3\times3\times3$ box. Choose either of the following adjacency rules.

- **Face neighbors** differ by $1$ in one coordinate and agree in every other coordinate.
- **Neighbors including diagonals** are distinct cells that differ by at most $1$ in each coordinate.

At the boundary count only the neighbors that belong to the box. A function is *harmonic* at a cell if its value there is the arithmetic mean of its neighbors' values.

**Theorem.** Fix any two distinct cells $p,q$ of $S\times W$. There are two distinct positions $x,y\in S$, depending only on the projections of $p,q$ onto $S$, such that **every** real function $f$ harmonic away from $p,q$ satisfies

$$
f(x,w)=f(y,w)\qquad\text{for every }w\in W.
$$

In particular, an all-distinct average array would have a unique minimum and maximum. Taking those two cells for $p,q$ gives a contradiction. The theorem also gives a pair of equal values in every three-dimensional slice, always at the same two positions within the slice.

## 1. How two symmetries can force equal values

On a finite connected undirected graph with vertex set $V$, define the Laplacian by

$$
(Lh)(a)=\sum_{b\sim a}\bigl(h(a)-h(b)\bigr).
$$

Harmonicity means $Lh=0$ at the given vertex. Write $\mathbf 1$ for the constant function $1$ and $e_s$ for the function equal to $1$ at $s$ and $0$ elsewhere. For a vertex $s$, there is a unique mean-zero function $g_s$ satisfying

$$
L g_s=e_s-\frac{\mathbf 1}{|V|}.
$$

Indeed, $L$ is symmetric and $\sum_a h(a)(Lh)(a)=\sum_{\{a,b\}\in E}(h(a)-h(b))^2$. Connectedness makes its kernel exactly the constants. Its image is therefore the mean-zero subspace, and fixing the mean determines the solution. Every graph symmetry fixing $s$ preserves $g_s$, since it preserves this equation and the mean.

If $f$ is harmonic away from $p,q$, then $Lf$ is supported on these two vertices. Summing $Lf$ over the graph gives zero because the contributions of the two ends of each edge cancel. Consequently $Lf=t(e_p-e_q)$ for some real $t$, and

$$
f=c\mathbf 1+t(g_p-g_q)
$$

for some constant $c$. Suppose a symmetry fixing $p$ sends $a$ to $b$, and a possibly different symmetry fixing $q$ also sends $a$ to $b$. Then $g_p(a)=g_p(b)$ and $g_q(a)=g_q(b)$, which forces $f(a)=f(b)$. This permits us to choose the symmetry separately for each exceptional cell.

## 2. Finding the two positions inside the cube

Let $u,v\in S$ be the projections of $p,q$. They may coincide. Permuting the three axes and independently reversing their signs are symmetries under either adjacency rule. They act on the full array by leaving every coordinate in $W$ fixed. By Section 1 it suffices to find distinct $x,y\in S$ and two signed coordinate permutations sending $x$ to $y$. The first must fix $u$ and the second must fix $v$.

First consider corners $x\in\{-1,1\}^3$. Among these corners, $u\cdot x$ determines the orbit of $x$ under the signed permutations fixing $u$. To see this, first change coordinate signs so that $u$ has only $0$ and $1$ entries. Its dot product with $x$ determines the number of positive signs in the coordinates where $u_i=1$. We can permute these coordinates freely. Where $u_i=0$, we can change signs freely. Thus two corners with the same dot product are carried to one another by a symmetry fixing $u$.

For $i=1,2,3$, form the column $c_i=(u_i,v_i)$. If some nonzero $\varepsilon\in\{-1,0,1\}^3$ satisfies

$$
\sum_{i=1}^3\varepsilon_i c_i=0,
$$

take corners with $x_i-y_i=2\varepsilon_i$. This is possible for each coordinate, and $x\ne y$. The displayed relation says precisely that $u\cdot x=u\cdot y$ and $v\cdot x=v\cdot y$. The corner observation supplies both required symmetries.

A zero column gives such a relation immediately, as do two columns equal up to sign. In all remaining cases we have three distinct types from the following four, up to sign.

$$
A=(1,0),\qquad B=(0,1),\qquad C=(1,1),\qquad D=(1,-1).
$$

If both $A$ and $B$ occur, the third is $A+B$ or $A-B$ up to sign and again supplies a relation. Otherwise, after exchanging the names of the two terminals if necessary, the three types are $A,C,D$. Reorder the coordinates and choose their signs so that

$$
u=(1,1,1),\qquad v=(0,1,-1).
$$

Here take $x=(-1,0,1)$ and $y=(1,-1,0)$. The cyclic permutation $(a,b,c)\mapsto(c,a,b)$ fixes $u$ and sends $x$ to $y$. The signed permutation $(a,b,c)\mapsto(-a,-c,-b)$ fixes $v$ and also sends $x$ to $y$. This settles the last case. Extending both symmetries by the identity on $W$ and applying Section 1 proves the theorem.

## Why the third direction matters

The following $3\times3$ array has nine distinct positive entries and obeys the averaging rule with diagonal neighbors included.

$$
\begin{pmatrix}1&615&491\\360&393&465\\386&405&421\end{pmatrix}
$$

For example, the eight neighbors of the central $393$ sum to $3144$, and the three neighbors of the bottom-right $421$ sum to $1263$. The remaining five nonextreme entries satisfy the same check. Thus requiring just two sides of length three would not imply the theorem's nonexistence conclusion. Owen's table in the original column already gives $615$ as the least possible maximum for this two-dimensional case.
