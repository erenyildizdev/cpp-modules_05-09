*This project has been created as part of the 42 curriculum by eryildiz.*

# C++ Module 09 · STL and Algorithms

[All modules](../README.md)

## Description

Three programs use different data structures for historical lookup, postfix expression evaluation, and sorting. The sorting program uses two independent top-down merge-sort implementations. The subject calls for Ford–Johnson merge-insertion, so that algorithmic requirement remains unmet.

## Learning Objectives

- Load records into an ordered container and resolve an exact or earlier date.
- Evaluate postfix expressions with explicit operand order and stack-depth checks.
- Trace recursive splitting and merging, separating algorithmic work from measured timing.

## Exercise Overview

| Exercise | Title | Container | Target |
| --- | --- | --- | --- |
| [ex00](ex00/) | Bitcoin Exchange | `std::map<std::string, float>` | `btc` |
| [ex01](ex01/) | Reverse Polish Notation | `std::stack<int>` | `RPN` |
| [ex02](ex02/) | PmergeMe | `std::vector<int>` and `std::deque<int>` | `PmergeMe` |

## ex00 · Bitcoin Exchange

### Input and dataset

`main` opens its single query-file argument. It loads `data.csv` from the working directory and skips the first line of both files. Database rows are split at the first comma, and `std::istringstream` extraction supplies a float rate. `db[date] = rate` assigns the rate by string key, so a repeated key replaces the preceding entry. Query rows use `|`, with trailing spaces or tabs removed from the date and leading spaces or tabs removed from the value. [Loader](ex00/BitcoinExchange.cpp) · [Driver](ex00/main.cpp)

The local course archive supplies a `date,exchange_rate` CSV with 1,612 distinct date rows. Its earliest key is 2009-01-02 and its latest key is 2022-03-29. The archive and CSV contain no provenance or redistribution notice that establishes publication permission. The GitHub edition retains the exchange source and expects a compatible, authorized dataset at runtime.

### Validation and ordered lookup

`isValidDate` checks a length of ten and hyphens at offsets 4 and 7. It does not check that the remaining characters are digits, or validate month, day, or leap-year rules. Correctly formatted, zero-padded ISO-style dates sort lexicographically in chronological order. That ordering is a precondition for calendar semantics. `isValidValue` uses double extraction and accepts `0 <= v <= 1000`. It does not require that extraction consume the whole token. The driver extracts a float separately for multiplication. [Validators](ex00/BitcoinExchange.cpp)

`getExchangeRate` calls `db.lower_bound(date)`. An exact hit returns directly. Otherwise, if the iterator equals `begin()`, it throws `std::runtime_error`. In other cases it decrements the iterator, even when the starting iterator was `end()` on a nonempty map.

| Query | `lower_bound` result | Final selection |
| --- | --- | --- |
| 2030-01-02 | 2030-01-03 (begin) | Earlier rate unavailable |
| 2030-01-03 | 2030-01-03 | Exact |
| 2030-01-05 | 2030-01-06 | 2030-01-03 |
| 2030-01-12 | End iterator | 2030-01-10 |
| Empty map, any date | Begin equals end | Earlier rate unavailable |

This illustrative lookup uses the keys 2030-01-03, 2030-01-06, and 2030-01-10. They are synthetic examples for ordering, independent of historical rates. For a selected illustrative rate of 2.5 and quantity 3, the arithmetic result is 7.5.

### Cost and failure paths

For `D` database rows and `U` distinct keys, database construction uses `O(D log(U + 1))` ordered-map operations and `O(U)` entry storage. Query lookup uses `O(log(U + 1))` key comparisons per line, alongside linear text parsing costs. The key order permits a predecessor search without scanning all rates.

The database loader does not check open or per-row extraction failures. A missing database therefore looks like an empty map at lookup. Invalid rate extraction can produce unvalidated or stale data. An all-whitespace value can pass the delimiter read and cause `substr(npos)` before the driver's exception handler for lookup. Even a date with non-digit fields can pass the shape check.

## ex01 · Reverse Polish Notation

`RPN::evaluate(const std::string& expression)` streams whitespace-separated tokens. A one-character digit pushes a value from 0 to 9. For `+ - * /`, it requires two stack entries and pops `b` before `a`. It then pushes `a op b`. This matters for subtraction and division. Division rejects zero. Any other token is invalid, and the final stack must contain exactly one result. The driver requires one expression argument and reports exceptions to standard error. [Evaluator](ex01/RPN.cpp) · [Driver](ex01/main.cpp)

Stack states below list the bottom first. The rightmost value is the top.

| Token | Operation | Stack after processing |
| --- | --- | --- |
| 8 | Push 8 | `[8]` |
| 3 | Push 3 | `[8, 3]` |
| - | Pop 3 then 8, push `8 - 3` | `[5]` |
| 2 | Push 2 | `[5, 2]` |
| * | Push `5 × 2` | `[10]` |
| 4 | Push 4 | `[10, 4]` |
| / | Push integer `10 / 4` | `[2]` |

An expression can fail through an invalid token, insufficient operands, division by zero, or a malformed final stack. `12`, `-2` and `2.0` are rejected as individual operands. Signed overflow and an out-of-range division result are unguarded. The evaluator does linear work in the expression length and uses stack space up to the number of pending operands. `std::stack<int>` uses its default underlying container.

## ex02 · PmergeMe

### Actual sorting algorithm

The functions `mergeInsertSortVectorImpl(std::vector<int>& seq)` and `mergeInsertSortDequeImpl(std::deque<int>& seq)` have the same recursive structure, expressed separately for each container. A sequence with at most one item returns immediately. Otherwise, the function copies ranges `[0, size / 2)` and `[size / 2, size)` into `left` and `right`, recursively sorts both, and uses `std::merge(left.begin(), left.end(), right.begin(), right.end(), seq.begin())` to write the result into the parent sequence. This is top-down **merge sort**. [Both implementations](ex02/PmergeMe.cpp)

The right half gets the extra item on odd sizes. There is no winner/loser pairing, preserved partner identity, main or pending chain, Jacobsthal schedule, or binary-insertion phase. `std::merge` reads the fronts of two sorted ranges and advances the selected input. For equal keys the left range takes precedence. The design sorts both containers but prints only the vector before and after.

```mermaid
flowchart TD
    Root["8 3 5 1 7"] --> Left["Left copy · 8 3"]
    Root --> Right["Right copy · 5 1 7"]
    Left --> L1["Leaf · 8"]
    Left --> L2["Leaf · 3"]
    L1 --> L3["Merge · 3 8"]
    L2 --> L3
    Right --> R1["Leaf · 5"]
    Right --> R2["Right copy · 1 7"]
    R2 --> R3["Leaf · 1"]
    R2 --> R4["Leaf · 7"]
    R3 --> R5["Merge · 1 7"]
    R4 --> R5
    R1 --> R6["Merge · 1 5 7"]
    R5 --> R6
    L3 --> Result["Final merge · 1 3 5 7 8"]
    R6 --> Result
```

### Worked source-derived trace

For `8 3 5 1 7`, the outer midpoint is 2. Recursion visits the left half first. The table shows all merge returns. A tail is copied when one input is exhausted, without a further head comparison.

| Merge | Sorted inputs | Selection order | Model comparisons |
| --- | --- | --- | ---: |
| Left half | `[8]` and `[3]` | 3, then tail 8 | 1 |
| Right's right half | `[1]` and `[7]` | 1, then tail 7 | 1 |
| Right half | `[5]` and `[1, 7]` | 1, 5, then tail 7 | 2 |
| Root | `[3, 8]` and `[1, 5, 7]` | 1, 3, 5, 7, then tail 8 | 4 |

The source-derived final sequence is `[1, 3, 5, 7, 8]` after eight merge-head comparisons in the independent model. The count is an explanation of this trace, with no runtime instrumentation in the C++ project.

### Input validation

`main` rejects zero arguments. `validateInput(char **argv)` applies `isdigit` to each character and uses `std::atoi`, rejecting negative results. Negative signs and plus signs fail the digit check. Zero and duplicate values pass. An empty argument contains no failing character and can become zero through `atoi`. Values outside the representable `int` range lack a checked conversion, so the negative-result check cannot establish a safe upper bound. `run` parses the arguments again to populate both containers. [Driver](ex02/main.cpp) · [Validator and runner](ex02/PmergeMe.cpp)

### Comparison, time, and storage

For `n > 1`, an individual merge of two nonempty ranges performs at most `n - 1` comparisons. An upper bound for the whole operation is:

```text
C(0) = C(1) = 0
C(n) <= C(floor(n / 2)) + C(ceil(n / 2)) + n - 1
```

Each active level also copies and rewrites elements. The sort takes `Θ(n log n)` time even when the values are already ordered. Copies and merges account for `O(n log n)` total element traffic. Live temporary elements decrease geometrically along an active recursion path, for `O(n)` peak extra element storage and `O(log n)` call depth. Argument validation and population add linear work in the total token length and element count. Both containers provide random-access iterators for the midpoint operations. Vector storage is contiguous, while deque storage is segmented in typical implementations. Those storage and allocation differences can affect measured times without changing this recurrence.

### Timing boundaries

`run` calls `clock()` before and after each sort, then reports `(end - start) / CLOCKS_PER_SEC × 10⁶` in microseconds with five fractional digits. Each measured interval includes recursive copies, merges, and destruction of temporary halves. Argument validation, container population, sequence printing, and timing-output formatting are outside the measured intervals. The vector runs first on the same parsed values. Resolution and timing semantics depend on the platform, and the code does not verify the deque's ordering at runtime. No timing comparison was measured for this documentation.

## Function and Algorithm Reference

| Declaration | Role |
| --- | --- |
| `static std::map<std::string, float> loadDatabase(const std::string& filename)` | Load rate fields into an ordered date table. [Header](ex00/BitcoinExchange.hpp) |
| `static float getExchangeRate(const std::map<std::string, float>& db, const std::string& date)` | Resolve exact match or ordered predecessor. [Header](ex00/BitcoinExchange.hpp) |
| `static int evaluate(const std::string& expression)` | Perform postfix stack reduction. [Header](ex01/RPN.hpp) |
| `static void run(char **argv)` | Validate arguments, create both containers, sort and print results. [Header](ex02/PmergeMe.hpp) |
| `void mergeInsertSortVectorImpl(std::vector<int>& seq)` and `void mergeInsertSortDequeImpl(std::deque<int>& seq)` | Sort recursive halves and merge to the destination. [Definitions](ex02/PmergeMe.cpp) |

The module requires an STL container per exercise and two in PmergeMe, with reuse restricted across exercises. The source directly uses map, stack, vector and deque. The stack adaptor also uses its default deque storage. The sort satisfies the two direct container choices and differs from the required Ford–Johnson algorithm.

## Dataset and Usage

Each directory contains a driver, declarations, implementation and Makefile. The exchange program needs a local, authorized `data.csv` in its working directory, with a header and `date,exchange_rate` records. Pass a separate file with a header and `date | value` query rows. Build and launch from ex00, or launch the binary from whichever directory holds the dataset:

```sh
cd ex00
make
./btc /path/to/queries.txt
```

From the module directory, the other targets can be built and run independently:

```sh
make -C ex01
./ex01/RPN '8 3 - 2 * 4 /'

make -C ex02
./ex02/PmergeMe 8 3 5 1 7
```

## Testing and Verification

All three programs and Makefiles were reviewed statically. The ordered lookup boundaries, RPN stack states, merge transitions, and final sort results were checked with an independent model. The model was also checked against sorted reference sequences for odd and even lengths, duplicates, already sorted ranges, and reversed ranges. The diagrams and example outputs are source-derived. The C++ programs, original Makefile builds, compiler diagnostics, timing, and memory behavior remain runtime-unverified.

## Known Limitations

The exchange parser checks date shape rather than calendar validity and does not fully validate rates or value tokens. Postfix arithmetic and sort parsing have unchecked integer boundaries. PmergeMe sorts both containers through merge sort, while curriculum conformance requires Ford–Johnson. The public exchange source depends on a separately available dataset.

## Resources

[Exchange lookup](ex00/BitcoinExchange.cpp) · [Postfix evaluator](ex01/RPN.cpp) · [Recursive sort](ex02/PmergeMe.cpp) · [Collection](../README.md)

## Author

**Eren Yıldız** (`eryildiz`).
