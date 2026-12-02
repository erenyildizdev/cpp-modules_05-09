*This project has been created as part of the 42 curriculum by eryildiz.*

# C++ Module 08 · Containers, Iterators, and Algorithms

[All modules](../README.md)

## Description

Module 08 uses standard containers through iterator interfaces. The exercises find the first matching value, compute pairwise distance extrema from integer data, and expose iteration over a stack adaptor.

## Learning Objectives

- Describe search with iterator ranges independently of container indexing.
- Choose an algorithm for minimum pair distance and use extrema for maximum pair distance.
- Extend an adaptor with access to its underlying container's iterators.

## Exercise Overview

| Exercise | Title | Implementation | Target |
| --- | --- | --- | --- |
| [ex00](ex00/) | Easy find | First-equal search across vector and list with `std::find`. | `EasyFind` |
| [ex01](ex01/) | Span | Bounded vector, adjacent gaps after sorting, and extrema scans. | `Span` |
| [ex02](ex02/) | Mutated abomination | Iterable `std::stack<T>` subclass. | `MutantStack` |

## Exercise Analysis

### ex00 · First equal element

`easyfind<T>(T& container, int value)` passes `begin()` and `end()` to `std::find`. It returns a dependent `typename T::iterator` for the first match and throws `std::runtime_error` if it reaches the end. The driver searches a vector of even numbers for 6 and a list of multiples of three for 9. Both calls use the same template. The API exposes a mutable iterator, and a const-container overload is absent. [Template](ex00/EasyFind.hpp) · [Driver](ex00/Main.cpp)

### ex01 · Shortest and longest span

`Span` stores capacity `_maxSize` and the values in `std::vector<int> _data`. `addNumber` checks capacity before appending. `addRange` accepts mutable vector iterators, computes `std::distance(begin, end)`, rejects a range that would exceed capacity, then inserts it at the end. It expects a valid forward-ordered range from one vector. Copy construction and assignment copy capacity and vector values. [Declaration](ex01/Span.hpp) · [Definitions](ex01/Span.cpp)

Both span methods reject fewer than two numbers. `shortestSpan() const` sorts a vector copy, preserving the original order, then checks successive differences. For sorted values `x[i] <= x[j]`, the difference between them is the sum of the nonnegative adjacent gaps between them. At least one adjacent gap is no greater than any non-adjacent distance. `longestSpan() const` instead subtracts the minimum from the maximum with two linear scans. A duplicate yields a zero shortest span.

| Stage | Driver example |
| --- | --- |
| Original | `6, 5, 17, 9, 11` |
| Sorted copy | `5, 6, 9, 11, 17` |
| Adjacent gaps | `1, 3, 2, 6` |
| Shortest | `min(1, 3, 2, 6) = 1` |
| Longest | `17 - 5 = 12` |

The driver also populates 10,000 integers, writes them to `random_numbers.txt` and adds the collected vector in one range. The file is created by running the driver and is not a required input. [Driver](ex01/Main.cpp)

### ex02 · Iterating over a stack

`MutantStack<T> : public std::stack<T>` aliases `std::stack<T>::container_type::iterator`. Its non-const `begin()` and `end()` return iterators from the adaptor's protected member `c`. The default underlying container is `std::deque<T>`. Iteration then goes from the bottom element toward the top while `push`, `pop` and `top` retain the inherited stack behavior. Mutations follow the underlying container's iterator invalidation rules. [Template](ex02/MutantStack.hpp)

The driver pushes 5 and 17, pops 17, then pushes 3, 5, 737 and 0. The expected iteration order is `5, 3, 5, 737, 0`. Its `std::list` receives matching operations for comparison. Copying into `std::stack<int> s(mstack)` copies the base state. The resulting base value exposes only the stack adaptor interface. [Driver](ex02/Main.cpp)

## Algorithmic Complexity

| Operation | Cost |
| --- | --- |
| `easyfind` | Up to `n` equality tests with constant extra state. |
| `Span::addNumber` | Amortized constant vector append after a constant capacity check. |
| `Span::addRange` | Constant distance for vector iterators, then insertion of `k` values. If storage grows, existing elements also move. |
| `Span::shortestSpan` | Linear copy and adjacent scan plus the cost of `std::sort`, typically `O(n log n)` comparisons. Requires an `O(n)` vector copy. |
| `Span::longestSpan` | Two linear scans, constant auxiliary state. |
| `MutantStack` traversal | Constant-time endpoints, `O(n)` visits. Iterator costs and invalidation follow `c`. |

## Function and Class Reference

| Declaration | Role |
| --- | --- |
| `typename T::iterator easyfind(T& container, int value)` | Return the first matching position or throw. [Definition](ex00/EasyFind.hpp) |
| `void Span::addRange(std::vector<int>::iterator begin, std::vector<int>::iterator end)` | Insert a whole range after checking available space. [Definition](ex01/Span.cpp) |
| `int shortestSpan() const`, `int longestSpan() const` | Find the distance extrema. [Declaration](ex01/Span.hpp) |
| `iterator begin()`, `iterator end()` | Expose the underlying adaptor traversal. [Definition](ex02/MutantStack.hpp) |

## Build and Usage

Each `ex00`–`ex02` contains its own `Main.cpp`, headers and Makefile. Build and run one target at a time, for example:

```sh
make -C ex01
./ex01/Span
```

The Span driver can overwrite `random_numbers.txt` in the working directory. `EasyFind` and `MutantStack` run their embedded drivers without arguments.

## Testing and Verification

All three exercises were reviewed statically. An independent check verified the Span example against all pair distances. Compilation, native iterator behavior, and performance remain unverified.

## Known Limitations

Span subtracts in signed `int`, so wide differences such as `INT_MAX - INT_MIN` can overflow. Its range API is specific to mutable vector iterators. `MutantStack` has no const iterator interface and exposes mutable elements below the top, which broadens the adaptor's normal access rules.

## Resources

[Generic search](ex00/EasyFind.hpp) · [Span](ex01/Span.cpp) · [Iterable stack](ex02/MutantStack.hpp) · [Collection](../README.md)

## Author

**Eren Yıldız** (`eryildiz`).
