*This project has been created as part of the 42 curriculum by mlrhali  \, obounakl.*

# push_swap

## Description

**push_swap** is a C program that sorts a stack of integers using only two stacks (`a` and `b`) and a limited set of instructions, while trying to output the smallest possible list of operations.

At the start, stack `a` contains the integers given as arguments (the first argument is the top of the stack, no duplicates) and stack `b` is empty. The goal is to have `a` sorted in ascending order (smallest number on top) and `b` empty. The program prints the operations on the standard output, one per line.

Available operations:

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top of `b` onto `a` / the top of `a` onto `b` |
| `ra` / `rb` / `rr` | Rotate `a` / `b` / both (first element becomes last) |
| `rra` / `rrb` / `rrr` | Reverse rotate `a` / `b` / both (last element becomes first) |

### Overview

The binary embeds **four strategies**, chosen at runtime:

| Selector | Strategy | Complexity (in number of operations) |
|----------|----------|--------------------------------------|
| `--simple` | Selection sort adaptation | O(n²) |
| `--medium` | Chunk-based sort | O(n√n) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` (default) | Chooses one of the three above from the measured disorder | O(n²) / O(n√n) / O(n log n) depending on the regime |

The **disorder** of the initial stack is measured before any move: it is the number of pairs `(i, j)`, `i < j`, with `a[i] > a[j]`, divided by the total number of pairs. It is 0 for a sorted stack and 1 for a reversed one.

An optional **benchmark mode** (`--bench`) prints statistics on `stderr` after the sorting.

### Project structure

```
.
├── Makefile
├── push_swap.h
├── main.c
├── algorithms/   adaptive_sort.c, simple_sort.c, medium_sort.c, medium_sort_utils.c,
│                 complex_sort.c, helpers_sort.c
├── bench/        init_bench.c, bench_help.c, print_bench.c
├── helpers/      check_duplicates.c, disorder.c, free_list.c, helpers.c,
│                 is_sorted.c, node_new.c
├── operations/   pa_pb.c, ra_rb_rr.c, rra_rrb_rrr.c, sa_sb_ss.c, stack_push.c,
│                 stack_rotate.c, stack_reverse_rotate.c, stack_swap.c
└── parsing/      atoi.c, ft_args.c, split.c, store_args.c, the_check_flags.c
```

Stacks are implemented as singly linked lists (`t_node`: `value`, `rank`, `next`). Every operation function (`sa`, `pb`, `ra`, ...) updates the stack, prints the operation name on `stdout` and increments the counters stored in a `t_opps` structure, which is what `--bench` displays.

### Contributions

| Learner | Work |
|---------|------|
| **mlrhali** | Adaptive sort,Medium sort, complex sort (radix), `init_bench`, `check_duplicates`, `disorder` (disorder computation), `is_sorted`, `node_new`, and all the operations (`operations/`) |
| **obounakl** | Parsing (`parsing/`), simple sort, bench printing (`print_bench`, `bench_help`), and the remaining helpers (`helpers.c`, `free_list`, `helpers_sort.c`) |
| **Both** | `main.c`, `Makefile`, `push_swap.h`, and the choice, discussion and review of the algorithms |

## Instructions

### Compilation

```bash
make        # builds ./push_swap
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

The project is compiled with `cc -Wall -Wextra -Werror`. It uses only `write`, `malloc`, `free` and `exit`, with no global variables and no external library (the needed helpers such as `ft_split`, `ft_putstr_fd` and `ft_putnbr_fd` are re-implemented in the project).

### Execution

```bash
./push_swap [strategy] [--bench] <integers...>
```

- `strategy` is one of `--simple`, `--medium`, `--complex`, `--adaptive` (default when omitted).
- `--bench` is optional and can be placed before or after the strategy selector. The flags must come before the numbers.
- The integers can be given as separate arguments or inside one quoted string separated by spaces.

Examples:

```bash
./push_swap 2 1 3 6 5 8
./push_swap --simple 5 4 3 2 1
./push_swap --complex "4 67 3 87 23"
./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt
ARG="4 67 3 87 23"; ./push_swap --adaptive $ARG | wc -l
```

### Behaviour

- No argument: nothing is displayed.
- Already sorted stack: no operation is displayed.
- Errors: `Error` followed by a newline is printed on `stderr`. Errors include arguments that are not integers, integers outside the `int` range, duplicate values, an unknown `--` option, an empty argument, and a conflicting combination of flags (two strategy selectors, or the same flag twice).

### Benchmark mode (`--bench`)

After the sorting, the following is written on `stderr` (the operations stay on `stdout`):

```
[bench] disorder:  <percentage with two decimals>%
[bench] strategy: <name> / <complexity class>
[bench] total_ops : <number of operations>
[bench] sa: .. sb: .. ss: .. pa: .. pb: ..
[bench] ra: .. rb: .. rr: .. rra: .. rrb: .. rrr: ..
```

In adaptive mode, the displayed complexity class is the one of the regime selected from the disorder.

## Algorithms

All complexities are expressed in **number of push_swap operations generated**, as required by the subject. Ranks (the position of each value in the sorted order, from `0` to `n-1`) are stored in the nodes and used by the medium and complex strategies, so these two work on ranks instead of raw values.

### Simple: selection sort adaptation, O(n²)

While stack `a` is not empty, the minimum of `a` is brought to the top using `ra` or `rra`, whichever direction is shorter, then pushed to `b` with `pb`. If `a` becomes sorted during the process, the loop stops. At the end, everything in `b` is pushed back with `pa`; since the minimums were pushed in increasing order, they come back so that `a` is sorted.

*Bound:* at most `n` extractions, each costing at most `n/2` rotations plus one `pb` and one `pa`, which gives O(n²) operations. No additional memory besides the stacks.

*Why this one:* it is simple, deterministic, and it stops early when the stack gets sorted, which suits a baseline algorithm.

### Medium: chunk-based sort, O(n√n)

1. Ranks are assigned and the chunk size is set to `√n` (integer square root).
2. **Push phase** (`push_chunks`): `a` is scanned from the top. An element whose rank is `<= pushed + chunk_size` (a sliding window of about `√n` ranks starting at the number of elements already pushed) is pushed to `b`. If the pushed element belongs to the lower part of the window (rank `< pushed`), `b` is rotated with `rb` so it goes to the bottom, keeping the bigger ranks of the window on top. Other elements are rotated away with `ra`. The loop also stops if the remaining part of `a` is already sorted and in place.
3. **Push-back phase** (`push_back_a`): the biggest remaining rank of `b` is located, brought to the top with `rb` or `rrb` (shortest direction) and pushed to `a` with `pa`. Elements come back in decreasing order, so `a` ends up sorted.

*Bound:* each pass over `a` pushes at least one full window (about `√n` elements), so there are about `n / √n = √n` passes, each costing at most `n` rotations, hence O(n√n) for the push phase. For the push-back phase, the structure created by the push phase keeps the next element to retrieve close to an end of `b`, which gives about `O(√n)` rotations per `pa` and O(n√n) overall; note that taken alone and in the strict worst case, searching the maximum in `b` can cost up to `n/2` rotations per element. Extra memory: only the rank stored in each node.

### Complex: LSD radix sort on ranks, O(n log n)

Ranks are assigned, then for each bit `i` from the least significant to the most significant bit of `n-1`:

- every element of `a` is examined once: if bit `i` of its rank is `0` it is pushed to `b` (`pb`), otherwise `a` is rotated (`ra`);
- then everything in `b` is pushed back to `a` (`pa`).

The algorithm stops early if `a` is already sorted.

*Bound:* there are `⌈log₂ n⌉` passes, and each pass costs at most `n` operations (`pb`/`ra`) plus at most `n` `pa`, so at most `2n` operations per pass: O(n log n). Extra memory: only the rank stored in each node.

### Adaptive: choice based on the disorder

The disorder is computed once, before any move, then:

| Disorder | Strategy used | Complexity |
|----------|---------------|------------|
| `< 0.2` | Simple (selection sort) | O(n²) |
| `0.2 <= disorder < 0.5` | Medium (chunks) | O(n√n) |
| `>= 0.5` | Complex (radix) | O(n log n) |

Additionally, stacks of **10 elements or fewer** always use the simple strategy.

*Rationale for the thresholds:* `0.2` and `0.5` are the boundaries of the three regimes defined by the subject (low, medium and high disorder), and each regime uses the algorithm of the matching complexity class. For very small stacks, the quadratic strategy costs very few operations, so the more elaborate strategies are not used there.

*Complexity argument:* the adaptive strategy only adds the disorder computation (done on the list, outside the operation count) and then runs one of the three strategies above, so its operation count is bounded by the bound of the regime it selects: O(n²) for low disorder, O(n√n) for medium disorder and O(n log n) for high disorder. Space is the same as the strategy selected (two stacks of at most `n` nodes in total, plus one rank per node).

## Resources

### References

- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort)
- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Sorting algorithm (overview)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Stack (abstract data type)](https://en.wikipedia.org/wiki/Stack_(abstract_data_type))
- The 42 push_swap subject (version 1.2)

### Use of AI

AI (Claude) was used for:

- a **static code review** of the project (checking the logic of the operations and algorithms, and spotting issues in the Makefile and in the benchmark output);
- **drafting this README** from the project's source code and the subject's requirements.

All the code was written by the two learners. AI-suggested changes were reviewed and understood by the team before being applied.