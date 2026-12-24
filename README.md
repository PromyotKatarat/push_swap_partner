*This project has been created as part of the 42 curriculum by kzin-min, pkatarat.*

# push_swap

## Description

`push_swap` is a C program that sorts a stack of unique integers using two
stacks (`a` and `b`) and a restricted set of stack operations, outputting the
sequence of operations on `stdout` to sort stack `a` in ascending order (with
the smallest value on top).

Following **Push_swap Subject v1.2**, this implementation:
- Computes the initial **disorder metric** (`mistakes / total_pairs`, from
  `0.00` to `1.00`) **before** performing any operations.
- Embeds **four distinct sorting strategies** selectable at runtime via
  `--simple`, `--medium`, `--complex`, and `--adaptive` (default).
- Provides an optional **`--bench`** mode that writes performance metrics
  (disorder %, selected strategy & complexity class, total operations, and
  per-operation counts) to `stderr` while keeping operations on `stdout`.
- Includes the bonus **`checker`** program (`checker_bonus.c`) to verify
  whether a stream of operations from `stdin` correctly sorts the given stack.
- Uses a custom `libft/` implementation and zero global variables.

### Allowed Operations

| Op | Effect |
|----|--------|
| `sa` / `sb` / `ss` | Swap the top two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top element from `b` to `a` / from `a` to `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both upward (top moves to bottom) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both downward (bottom moves to top) |

## Instructions

### Compilation

```bash
make            # builds libft/libft.a and ./push_swap
make bonus      # builds ./checker
make clean      # removes object files
make fclean     # removes object files, libft.a, push_swap, and checker
make re         # full rebuild
```

All sources are compiled with `cc -Wall -Wextra -Werror`.

### Execution

```bash
# Default mode (--adaptive)
./push_swap 4 67 3 87 23

# Force a specific sorting strategy
./push_swap --simple   4 67 3 87 23
./push_swap --medium   4 67 3 87 23
./push_swap --complex  4 67 3 87 23
./push_swap --adaptive 4 67 3 87 23

# Quoted / mixed argument formats
./push_swap "4 67 3" 87 23

# Benchmark mode (metrics printed to stderr; operations remain on stdout)
ARG="4 67 3 87 23"
./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker $ARG
cat bench.txt

# Bonus checker
./push_swap 4 67 3 87 23 | ./checker 4 67 3 87 23
```

### Error Handling

- No arguments: prints nothing and exits with status `0`.
- Already-sorted input: prints nothing on `stdout` (`0` operations).
- Invalid input (non-integers, values outside `int`, duplicates, empty or
  whitespace-only arguments, unknown `--` flags; and any `--` flag in
  `checker`, or invalid/malformed instructions on `stdin`): prints `Error\n`
  on `stderr` and exits with status `1`.

## Algorithms & Complexity

All input values are stored in singly linked lists (`t_stack`) and normalized
to ranks `0 .. n - 1` (`normalize.c`) before sorting, preserving relative order
across the full `INT_MIN..INT_MAX` range.

For small inputs (`n <= 5`), every strategy delegates to `sort_small()`
(`sort.c`), which handles `n = 2` (at most `1` op), `n = 3` (at most `3` ops),
and `n = 4, 5` by pushing the smallest elements to `b`, sorting the last three
in place, and pushing them back (at most `11` ops for `n = 5`).

### Disorder Metric (`disorder.c`)

Computed **before any stack move** across all pairs `(i, j)` with `i < j`:

```text
disorder = mistakes / total_pairs    (a pair is a mistake when a[i] > a[j])
```

- `0.00` (`0.00%`): already sorted.
- `1.00` (`100.00%`): strictly descending.

To avoid floating-point rounding drift and ensure two decimal places (e.g.,
`71.05%`), `print_bench.c` scales the ratio to basis points using `long long`
arithmetic and pads single-digit fractional values with a leading `0`.

### Required Strategies

| Flag | Class (op model) | Algorithm | Files |
|------|------------------|-----------|-------|
| `--simple` | $O(n^2)$ | **LIS-preserving insertion sort**: finds the longest increasing subsequence using $O(n^2)$ DP, keeps those elements in `a`, pushes out-of-order elements to `b`, and reinserts each element at its sorted circular position choosing the minimum combined rotation count (`ra`/`rra` + `rb`/`rrb`). | `lis.c`, `sort_simple.c` |
| `--medium` | $O(n\sqrt{n})$ | **Chunk-based butterfly sort**: pushes elements from `a` to `b` using a sliding window of width `1.5 * sqrt(n)`, rotating lower-band values to the bottom of `b`, then pulls maxima back from `b` to `a`. | `sort_medium.c` |
| `--complex` | $O(n \log n)$ | **LSD binary radix sort**: iterates over each bit of the normalized rank from LSB to MSB; pushes `0`-bits to `b` (`pb`), rotates `1`-bits in `a` (`ra`), then pushes all elements back to `a` (`pa`). | `sort_complex.c` |
| `--adaptive` | Regime-based | Dispatches based on initial disorder (`strategy.c`): `< 0.2` → `SIMPLE`, `0.2 <= d < 0.5` → `MEDIUM`, `>= 0.5` → `COMPLEX`. | `strategy.c`, `sort.c` |

### Threshold Rationale & Complexity Arguments

- **Low disorder (`disorder < 0.2` → `SIMPLE`, $O(n^2)$):**
  When the input is mostly sorted, the LIS covers most of stack `a`. Only the
  small set of out-of-order elements needs to be moved to `b` and reinserted,
  yielding very few operations (avg `365` for `n = 100`, avg `3081` for
  `n = 500`). Worst-case upper bound in the Push_swap op model: $O(n^2)$
  operations, with $O(n)$ auxiliary memory for the DP/mask buffers (freed
  before reinsertion; falls back to `sort_complex` if `malloc` fails).
- **Medium disorder (`0.2 <= disorder < 0.5` → `MEDIUM`, $O(n\sqrt{n})$):**
  Partitioning ranks across windows of width $\approx 1.5\sqrt{n}$ keeps both
  stacks balanced during the push phase and bounds the distance to each
  maximum during extraction. Upper bound in the Push_swap op model:
  $O(n\sqrt{n})$ operations and $O(n)$ space.
- **High disorder (`disorder >= 0.5` → `COMPLEX`, $O(n \log n)$):**
  LSD binary radix sort processes $\lceil \log_2 n \rceil$ bits, performing
  at most $2n$ operations per pass (`n` inspections + up to `n` pushes back).
  This guarantees strict $O(n \log n)$ operations in every input distribution
  (exact `1084` ops for `n = 100`, `6784` ops for `n = 500`) and $O(n)$ space.

## Performance Benchmark

Tested on WSL (Linux) using [ft_ps_tester](https://github.com/italoalmeida0/ft_ps_tester)
with `--bonus ./push_swap` over the full `INT_MIN..INT_MAX` range
(**100 random tests per size/mode**, 800 total — **0 fails, 0 warnings** in the
performance table):

| Size | Mode | Min | Avg | Max | 42 Grade | Fails / Warn |
|------|------|----:|----:|----:|----------|--------------|
| 100 | `--simple` | 285 | 365 | 458 | Excellent (`< 700`) | 0 / 0 |
| 100 | `--medium` | 428 | 535 | 620 | Excellent (`< 700`) | 0 / 0 |
| 100 | `--complex` | 1084 | 1084 | 1084 | Good (`< 1500`) | 0 / 0 |
| 100 | `--adaptive` | 321 | 594 | 1084 | Avg Excellent / Max Good | 0 / 0 |
| 500 | `--simple` | 2483 | 3081 | 3548 | Excellent (`< 5500`) | 0 / 0 |
| 500 | `--medium` | 3537 | 4508 | 5159 | Excellent (`< 5500`) | 0 / 0 |
| 500 | `--complex` | 6784 | 6784 | 6784 | Good (`< 8000`) | 0 / 0 |
| 500 | `--adaptive` | 2938 | 4662 | 6784 | Avg Excellent / Max Good | 0 / 0 |

Additional checks (all passed):
- **Small-N (`N = 3`, `N = 5`):** exhaustive permutations — max `3` ops (`N = 3`) and max `11` ops (`N = 5`) across all modes.
- **Reversed input (100% disorder):** `N = 3, 5, 10, 50, 100, 500` all sorted (`OK`).
- **Already-sorted input:** `0` operations across all sizes and modes.
- **Error handling & split arguments:** `21/21` passed (including `INT_MIN`/`INT_MAX`, overflows, duplicates, `+0`/`-0`, empty args).
- **Benchmark mode (`--bench`):** `12/12` strategy and disorder % checks passed accurately.
- **Memory & crashes (`valgrind`):** `0 B` leaked, `0` memory errors, no crashes across both `push_swap` (5/5) and `checker` (3/3).
- **Bonus `checker`:** all error management, `KO`, `OK`, and `valgrind` tests passed.

*(Subject VI.6 thresholds: `100` → `< 2000` pass, `< 1500` good, `< 700`
excellent; `500` → `< 12000` pass, `< 8000` good, `< 5500` excellent.)*

## Files

| File | Purpose |
|------|---------|
| `main.c` | Entry point, state initialization, solver flow, and bench trigger |
| `parse_args.c`, `parse_int.c` | Flag/argument parsing, splitting, `int` bounds and duplicate validation |
| `stack.c`, `stack_move.c` | Linked-list stack helpers and primitive stack mutations |
| `op_swap.c`, `op_push.c`, `op_rotate.c`, `op_rrotate.c` | The 11 stack operations with op counting and printing |
| `utils.c` | Duplicate check, shortest-direction rotation (`bring_pos_top`), op recorder |
| `normalize.c` | Rank normalization (`0 .. n - 1`) |
| `disorder.c` | Initial disorder computation (`mistakes`, `total_pairs`) |
| `strategy.c` | Adaptive strategy selection from disorder thresholds |
| `sort.c` | `sort_two`, `sort_three`, `sort_small` (`n <= 5`), and dispatcher |
| `lis.c`, `sort_simple.c` | $O(n^2)$ LIS-preserving insertion sort |
| `sort_medium.c` | $O(n\sqrt{n})$ chunk-based butterfly sort |
| `sort_complex.c` | $O(n \log n)$ LSD binary radix sort |
| `print_bench.c` | `--bench` report output to `stderr` |
| `checker_bonus.c` | Bonus `checker` program reading operations from `stdin` |
| `push_swap.h`, `Makefile` | Prototypes, structs, and build rules (`all`, `bonus`, `clean`, `fclean`, `re`) |
| `libft/` | Custom C helper library |

## Contributions

- **`kzin-min`:** Core architecture and `libft/` integration, linked-list
  stack representation and primitive operations (`stack.c`, `stack_move.c`,
  `op_*.c`), argument parsing and validation (`parse_args.c`, `parse_int.c`,
  `utils.c`), rank normalization (`normalize.c`), disorder metric
  (`disorder.c`), initial adaptive dispatch (`strategy.c`), `sort_two` /
  `sort_three`, chunk-based butterfly sort (`sort_medium.c`), LSD binary radix
  sort (`sort_complex.c`), and benchmark output (`print_bench.c`).
- **`pkatarat`:** `sort_small` (`n <= 5`) integration across all strategies
  (`sort.c`, `sort_medium.c`, `sort_complex.c`), upgrade of `--simple` to
  LIS-preserving insertion sort (`lis.c`, `sort_simple.c`), bug fixes in
  adaptive threshold logic (`strategy.c`) and disorder fractional zero-padding
  (`print_bench.c`), bonus `checker` implementation (`checker_bonus.c`),
  `Makefile` `bonus` target, testing, and this `README.md`.

## Resources

- 42 `push_swap` Subject v1.2
- [ft_ps_tester](https://github.com/italoalmeida0/ft_ps_tester) — automated
  tester for disorder levels, `--basic`, `--bench`, `--bonus`, and performance
- Classic references:
  - Longest Increasing Subsequence (dynamic programming)
  - Chunk/range-based stack sorting (butterfly partition)
  - LSD binary radix sort for stacks

### AI Usage

AI assistance (Antigravity / Gemini) was used to:
- Audit test failures from `ft_ps_tester` and identify the root causes in
  `sort_small`, `sort_simple`, `strategy.c`, and `print_bench.c`.
- Assist with adapting the LIS-preserving insertion sort (`lis.c`,
  `sort_simple.c`), `sort_small` (`sort.c`), and bonus `checker_bonus.c` to
  the existing linked-list architecture and `Makefile`.
- Check static Norminette constraints (function length, function count, line
  width) and draft this `README.md`.
