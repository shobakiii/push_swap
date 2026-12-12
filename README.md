*This project has been created as part of the 42 curriculum by oalqawas, mghanmiy.*

# push_swap

## Description

`push_swap` is a 42 algorithmic project focused on sorting a stack of unique integers in ascending order using two stacks (`a` and `b`) and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`).

This repository implements the **mandatory part** of the project. Before executing any sorting moves, the program computes a **disorder metric** $\in [0, 1]$ representing the ratio of inverted pairs in stack `a`, normalizes input values via coordinate compression, and dynamically dispatches between four distinct sorting strategies (`--simple`, `--medium`, `--complex`, and the default `--adaptive` mode) while minimizing the total number of generated operations in the **Push_swap operation model**.

An optional `--bench` flag outputs execution diagnostics to `stderr` (computed disorder percentage, selected strategy and complexity class, total operation count, and a per-operation breakdown) while keeping the operation stream clean on `stdout`.

---

## Project Architecture

```text
push_swap/
├── includes/
│   └── push_swap.h
├── srcs/
│   ├── metrics/
│   │   ├── bench.c
│   │   └── disorder.c
│   ├── operations/
│   │   ├── push.c
│   │   ├── rev_rotate.c
│   │   ├── rotate.c
│   │   └── swap.c
│   ├── parsing/
│   │   ├── parse_args.c
│   │   └── validation.c
│   ├── stack/
│   │   ├── index_utils.c
│   │   ├── stack_init.c
│   │   └── stack_utils.c
│   └── strategies/
│       ├── strat_adaptive.c
│       ├── strat_complex.c
│       ├── strat_medium.c
│       └── strat_simple.c
├── main.c
├── Makefile
└── README.md
```

---

## Instructions

### Compilation

Compile the `push_swap` executable using the provided `Makefile` (`cc` with `-Wall -Wextra -Werror`):

```bash
make
```

Standard cleanup targets are also available:

```bash
make clean      # Remove object files
make fclean     # Remove object files and binary
make re         # Recompile from scratch
```

### Execution

Pass a list of integers as arguments (either space-separated arguments or a single quoted string):

```bash
./push_swap 2 1 3 6 5 8
```

#### Strategy Selection Flags

| Flag | Strategy | Complexity Class | Description |
| :--- | :--- | :--- | :--- |
| `--adaptive` | Adaptive *(default)* | Regime-dependent | Selects strategy dynamically based on initial disorder |
| `--simple` | Simple | $O(n^2)$ | Forces the quadratic baseline sorting algorithm |
| `--medium` | Medium | $O(n\sqrt{n})$ | Forces the sub-quadratic chunk-based sorting algorithm |
| `--complex` | Complex | $O(n \log n)$ | Forces the logarithmic-linear sorting algorithm |

#### Benchmark Mode & Verification

Run with `--bench` to inspect metrics on `stderr` while piping operations to `checker_linux`:

```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
cat bench.txt
```

Example `--bench` output:

```text
[bench] disorder: 49.93%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 5919
[bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
[bench] ra: 3120 rb: 890 rr: 0 rra: 0 rrb: 909 rrr: 0
```

#### Error Handling

The program prints `Error\n` to `stderr` and exits cleanly if given non-integer tokens, integers outside the 32-bit signed `int` range (`INT_MIN` to `INT_MAX`), or duplicate values. If no arguments are passed or the input is already sorted, it outputs no operations and exits cleanly.

---

## Algorithms & Complexity Justification

In `push_swap`, algorithmic complexity is evaluated by the **number of generated stack operations** rather than standard array memory accesses.

### 1. Disorder Metric Calculation

Before performing any stack moves, the initial disorder of stack `a` is computed by counting all inverted pairs ($a[i] > a[j]$ for $i < j$) divided by the total number of pairs $\frac{n(n-1)}{2}$:

$$\text{disorder} = \frac{\text{mistakes}}{\text{total\_pairs}} \in [0, 1]$$

* $\text{disorder} = 0$: Stack `a` is already sorted in ascending order.
* $\text{disorder} = 1$: Stack `a` is sorted in strictly descending order.

### 2. Small-Stack Optimizations ($n \le 5$)

For very small inputs, dedicated constant-time routines bypass general partitioning overhead:
* **$n = 2$:** Single `sa` if out of order.
* **$n = 3$ (`sort_three`):** Direct 5-case comparison tree sorting stack `a` in at most **2 operations**.
* **$n \in \{4, 5\}$ (`sort_five`):** Extracts the smallest element(s) to stack `b` using shortest-path rotation (`ra` or `rra`), applies `sort_three` on `a`, and pushes back with `pa` in at most **12 operations**.

### 3. Implemented Strategies ($n > 5$)

1. **Simple Strategy — $O(n^2)$ (`--simple`)**
   * **Method:** Min-extraction sorting. Repeatedly locates the minimum element in stack `a`, rotates it to the top via the shortest path (`ra` or `rra`), and pushes it to stack `b` (`pb`) until stack `a` is empty (or reduced to 3 elements), then pushes all elements back to `a` (`pa`).
   * **Complexity:** Each of the $n$ elements requires at most $\lfloor n/2 \rfloor$ rotations to reach the top of stack `a`, yielding an upper bound of $O(n^2)$ operations and $O(n)$ space across both stacks.
   * **Justification:** Minimal constant overhead and efficient when very few inversions exist.

2. **Medium Strategy — $O(n\sqrt{n})$ (`--medium`)**
   * **Method:** Coordinate compression (assigning sorted rank indices $0$ to $n-1$) combined with **chunk-based partitioning** into $\approx \sqrt{n}$ value ranges. Elements falling within the active chunk window are pushed to stack `b` (`pb`) and pre-positioned with `rb` to form a butterfly/hourglass distribution, then re-inserted into stack `a` (`pa`) in descending order by rotating the maximum element in `b` to the top via `rb`/`rrb`.
   * **Complexity:** Partitioning across $\sqrt{n}$ chunks requires $O(n)$ pushes and $O(n\sqrt{n})$ rotations; re-inserting $n$ elements from stack `b` scans at most $O(\sqrt{n})$ positions per chunk window, resulting in $O(n\sqrt{n})$ total operations and $O(n)$ space.
   * **Justification:** Exploits partial order locality with low constant factors, achieving ~540–615 operations on $n = 100$ and ~5,425–6,075 operations on $n = 500$.

3. **Complex Strategy — $O(n \log n)$ (`--complex`)**
   * **Method:** **Coordinate-indexed Binary Radix Sort (LSD)**. Input values are normalized to their sorted rank indices $[0, n-1]$ so negative numbers and arbitrary integer gaps are handled uniformly in $\lceil \log_2 n \rceil$ bits. For each bit position $b$ from least significant to most significant, elements with bit $b = 0$ are pushed to stack `b` (`pb`) while elements with bit $b = 1$ rotate in `a` (`ra`), followed by pushing all elements from `b` back to `a` (`pa`).
   * **Complexity:** Over $\lceil \log_2 n \rceil$ bit passes, each element triggers at most 2 operations (`pb` + `pa` or `ra`), guaranteeing a deterministic upper bound of $\approx 2n \lceil \log_2 n \rceil \in O(n \log n)$ operations and $O(n)$ auxiliary space.
   * **Justification:** Completely immune to worst-case input permutations on large datasets ($n = 100$ completes in 1,084 operations; $n = 500$ completes in 6,784 operations).

4. **Adaptive Strategy (`--adaptive`, Default)**
   * **Rationale for Thresholds:**
     * **Low Disorder ($\text{disorder} < 0.2$) $\rightarrow O(n^2)$:** When fewer than 20% of pairs are inverted, the stack is nearly sorted. Simple min-extraction resolves local inversions directly without paying full-pass chunk or bitwise sweep overhead.
     * **Medium Disorder ($0.2 \le \text{disorder} < 0.5$) $\rightarrow O(n\sqrt{n})$:** Moderate disorder introduces enough scattered values that quadratic rotations degrade rapidly, while $\sqrt{n}$ chunk partitioning outperforms full bitwise passes in operation count.
     * **High Disorder ($\text{disorder} \ge 0.5$) $\rightarrow O(n \log n)$:** Heavy disorder (including reverse-sorted inputs) approaches the worst case for comparison-based rotations; switching to binary Radix sort guarantees predictable, scalable performance well below the 42 benchmark limits.

### 4. Performance Benchmark Summary

| Input Size | Pass Target | Good Target | Excellent Target | Measured Range (`--adaptive`) |
| :--- | :--- | :--- | :--- | :--- |
| **100 integers** | `< 2,000` | `< 1,500` | `< 700` | **543 – 1,084 ops** *(avg ~854)* |
| **500 integers** | `< 12,000` | `< 8,000` | `< 5,500` | **5,425 – 6,784 ops** *(avg ~6,275)* |

---

## Team Contributions

* **`oalqawas`**: Implemented `main.c`, stack initialization and utility modules (`stack_init.c`, `stack_utils.c`, `index_utils.c`), stack operation primitives (`push.c`, `swap.c`, `rotate.c`, `rev_rotate.c`), the $O(n \log n)$ Radix sort strategy (`strat_complex.c`), the `--bench` reporting module (`bench.c`), and `Makefile` build configuration.
* **`mghanmiy`**: Implemented input parsing and validation (`parse_args.c`, `validation.c`), the initial disorder metric calculation (`disorder.c`), the $O(n^2)$ simple sorting strategy (`strat_simple.c`), the $O(n\sqrt{n})$ chunk-based medium sorting strategy (`strat_medium.c`), the `--adaptive` regime dispatcher (`strat_adaptive.c`), and benchmark/memory-leak testing.

---

## Resources

### References & Documentation
* Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching* — Analysis of inversions, insertion/selection sorting, and radix sorting.
* [Radix Sort Algorithm — GeeksforGeeks](https://www.geeksforgeeks.org/radix-sort/) — Least Significant Digit (LSD) bitwise sorting fundamentals.
* [Big-O Cheat Sheet](https://www.bigocheatsheet.com/) — Time and space complexity reference.
* 42 Norm v4 Documentation & `push_swap` Subject Specification (v1.2).

### Use of AI
AI tools were used strictly in accordance with the 42 AI guidelines as a learning and productivity aid:
* **Algorithm Analysis & Edge-Case Brainstorming:** Discussed complexity bounds in the Push_swap operation model and generated stress-test input cases (duplicate tokens, `INT_MIN`/`INT_MAX` boundaries, sorted and reverse-sorted arrays).
* **Documentation:** Assisted in structuring and formatting this `README.md` file.
* All C source code, memory management, and Norminette compliance were written, reviewed, and verified manually by both teammates.
