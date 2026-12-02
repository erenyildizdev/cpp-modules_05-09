*This project has been created as part of the 42 curriculum by eryildiz.*

# C++ Modules 05–09

## Description

This collection covers the advanced portion of the 42 School Common Core C++ sequence. Sixteen independently built exercises progress from exceptions and type-system operations to templates, standard containers, and three data-processing algorithms. The documentation distinguishes curriculum requirements, implementation choices, and source-derived verification.

The GitHub history starts with the consolidation of five local module snapshots. The exercise layout and source bytes preserve the original implementations.

## Learning Progression

```mermaid
flowchart LR
    A["05 · Grades, exceptions, and abstract forms"] --> B["06 · Scalar casts and RTTI"]
    B --> C["07 · Function and class templates"]
    C --> D["08 · Generic search and STL adaptors"]
    D --> E["09 · Ordered lookup, RPN, and merge sort"]
```

| Module | Exercises | Main work |
| --- | ---: | --- |
| [05 · Repetition and Exceptions](cpp05/README.md) | 4 | Grade invariants, signing and execution, exception hierarchy, form factory |
| [06 · C++ Casts](cpp06/README.md) | 3 | Scalar conversion, address round trip, runtime type identification |
| [07 · C++ Templates](cpp07/README.md) | 3 | Generic comparison and swapping, callback traversal, owning array |
| [08 · Containers, Iterators, and Algorithms](cpp08/README.md) | 3 | Iterator search, shortest and longest spans, iterable stack |
| [09 · STL and Algorithms](cpp09/README.md) | 3 | Date-key lookup, postfix evaluation, vector and deque merge sort |

All listed exercise directories are present. The module pages document implementation gaps, including grade initialization, scalar parsing, and the difference between Module 09's required Ford–Johnson algorithm and the implemented top-down merge sort.

## Advanced C++ Concepts

- **Exceptions and polymorphism.** `Bureaucrat` uses typed exceptions for grade boundaries. `AForm` defines virtual execution, while concrete forms validate permissions and perform different actions. [Module 05](cpp05/README.md)
- **Type conversion and lifetime.** `ScalarConverter` checks destination ranges. `Serializer` carries a live object's address through `uintptr_t`. `Identify` tests dynamic type through pointer and reference casts. [Module 06](cpp06/README.md)
- **Compile-time generic programming.** `swap`, `min`, `max` and `iter` specialize for their arguments. `Array<T>` owns its storage, exposes const and mutable subscripts, and allocates independent storage when copied. [Module 07](cpp07/README.md)
- **Containers and iterators.** `easyfind` accepts both vector and list iterators. `Span` uses vector storage and standard algorithms. `MutantStack` exposes traversal of its inherited adaptor's underlying container. [Module 08](cpp08/README.md)

## Algorithms and Data Structures

| Operation | Representation | Source-level cost |
| --- | --- | --- |
| First equal element | Iterator range searched with `std::find` | `O(n)` time, `O(1)` auxiliary space |
| Shortest / longest span | Sorted vector copy for shortest, extrema scans for longest | Shortest costs a sort plus a linear pass. Longest is `O(n)`. |
| Historical rate selection | `std::map<std::string, float>` and `lower_bound` | `O(log d)` key comparisons per query for `d` stored dates |
| Postfix evaluation | `std::stack<int>` holding partial results | `O(b)` for `b` input bytes and `O(t)` worst-case stack space for `t` tokens |
| Merge sort | Two recursive implementations over `std::vector<int>` and `std::deque<int>` | `Θ(n log n)` sorting work, `O(n)` peak auxiliary element storage |

[Span implementation](cpp08/ex01/Span.cpp) · [Ordered lookup, RPN trace, and merge-sort trace](cpp09/README.md)

## Engineering Competencies

The source demonstrates precondition checks before state changes, explicit ownership and value copying, interface-level dispatch, iteration over container abstractions, ordered search, operand-stack evaluation, and recurrence-based algorithm analysis. The module notes show where these techniques succeed and where boundary checks or exception guarantees are incomplete.

## Technical Constraints

The subjects target C++98 and require warning flags `-Wall -Wextra -Werror`. The exercise Makefiles use `c++` with these flags and `-std=c++98`. Shared rules restrict external libraries, C-style formatted I/O and allocation, namespace directives and `friend` unless explicitly authorized. Canonical form applies from Module 02 with specific exceptions. Modules 05–07 precede the STL container and algorithm exercises. Modules 08–09 apply standard containers and iterators directly, with extra container-use rules in Module 09.

The Makefile flags establish intent. Standard conformance and toolchain portability are addressed where the sources provide evidence.

## Repository Structure

```text
.
├── README.md
├── cpp05/   README.md, ex00–ex03
├── cpp06/   README.md, ex00–ex02
├── cpp07/   README.md, ex00–ex02
├── cpp08/   README.md, ex00–ex02
└── cpp09/   README.md, ex00–ex02
```

## Build and Usage

Use a compatible `c++` compiler and Make. Build one exercise at a time from the root or its own directory:

```sh
make -C cpp06/ex00
./cpp06/ex00/Convert 42

make -C cpp09/ex02
./cpp09/ex02/PmergeMe 8 3 5 1 7
```

Each module's exercise table gives the exact executable name. The `btc` exercise requires an authorized local `data.csv` in its working directory. The original course dataset's redistribution rights could not be verified, so it is kept outside the GitHub edition. [Dataset provenance and usage](cpp09/README.md#dataset-and-usage)

## Testing and Verification

All 16 exercises were reviewed statically, including their Makefile recipes. A local independent model checked the lookup, postfix, span, and sorting examples. This Windows environment had neither a compatible C++ compiler and Make setup nor an installed WSL distribution. Native compilation, execution, memory and sanitizer checks, and timing measurements remain unverified.

## Resources

- [Form workflow and exception paths](cpp05/README.md)
- [Conversion branches and RTTI](cpp06/README.md)
- [Template contracts and storage](cpp07/README.md)
- [Iterator and span behavior](cpp08/README.md)
- [Data processing and sorting traces](cpp09/README.md)

**AI assistance.** Codex assisted with the local subject and source review, documentation, diagrams, and independent verification of the worked examples and publication snapshot.

## Author

**Eren Yıldız** (`eryildiz`), identified by the original module commit records.
