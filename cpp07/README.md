*This project has been created as part of the 42 curriculum by eryildiz.*

# C++ Module 07 · C++ Templates

[All modules](../README.md)

## Description

Three exercises use compile-time generic programming in progressively larger units. Function templates operate on comparable or copyable values, `iter` separates traversal from the operation, and `Array<T>` owns dynamically allocated storage.

## Learning Objectives

- Define template contracts through operations available on their argument types.
- Provide const and mutable callback or indexing paths.
- Copy owning arrays into independent storage and guard indexed access.

## Exercise Overview

| Exercise | Title | Implementation | Target |
| --- | --- | --- | --- |
| [ex00](ex00/) | Start with a few functions | Generic `swap`, `min`, and `max`. | `WhatEver` |
| [ex01](ex01/) | Iter | Invoke a read-only or mutating callback for every item. | `Iter` |
| [ex02](ex02/) | Array | Owning `Array<T>` with copying and bounds-checked indexing. | `Array` |

## Exercise Analysis

### ex00 · Function templates

`swap(T& a, T& b)` copy-constructs a temporary from `a` and uses two assignments. `min` compares with `<`, and `max` compares with `>`. Both accept two const references and return a const reference to one argument. On equality, both choose the second. Lifetimes of the returned references depend on the operands. The driver supplies a `Point` with two comparison operators and an output overload. With values 5 and 10 it demonstrates that the template needs the relevant operations rather than a numeric type. Calls use `::swap`, `::min`, and `::max` to name the global templates. [Definitions](ex00/WhatEver.hpp) · [Driver](ex00/main.cpp)

### ex01 · Generic traversal

`Iter.hpp` supplies mutable `T*` and const `const T*` overloads with matching function-pointer signatures. Each repeats `func(array[i])` from index 0 through `length - 1`. An empty range performs no calls. The driver prints `{1,2,3,4,5}`, applies a callback that increments by reference, prints again, and performs a second increment. Static states after the two mutations are `{2,3,4,5,6}` and `{3,4,5,6,7}`. Traversal does not own the array, and valid pointers, length, and callback are caller preconditions. [Templates](ex01/Iter.hpp) · [Driver](ex01/main.cpp)

### ex02 · Owning array

`Array<T>` stores a `T* _data` and `size_t _size`. The empty constructor gives a null pointer and size zero. The sized constructor uses exactly `new T[n]`. The destructor calls `delete[]`. Both subscript overloads throw `std::out_of_range` when the index is at or above the size, then return a mutable or const reference depending on the object. Passing a negative integer converts it to an unsigned `size_t` before checking. [Declaration](ex02/Array.hpp) · [Definitions](ex02/Array.tpp)

The copy constructor starts empty and delegates to assignment. Assignment checks for self-assignment, frees its current array, allocates a new one, and copies elements by assignment. After successful copying, changing an element of the copy leaves the corresponding element in the original unchanged, subject to `T`’s own copy semantics. The driver exercises construction, copying, assignment, negative and upper-bound indices, and `Array<std::string>`. [Driver](ex02/main.cpp)

```mermaid
flowchart LR
    A["Original Array of T"] -->|owns| P["Original allocation"]
    A -->|copy construction or assignment| B["Destination Array of T"]
    B -->|owns| Q["New allocation with element copies"]
```

## Template Contracts and Complexity

Definitions are available at instantiation through headers or the included `Array.tpp`. `swap` requires copy construction and assignment and takes the cost of those operations. `min` and `max` use one comparison and store no copy. `iter` is linear in element count plus callback work, with constant traversal state. Array storage scales linearly in `n`, and a copy visits all `n` elements. Sized construction invokes default constructors for class elements. Index bounds and `size()` are constant-time.

The sized constructor default-initializes elements. Scalar elements such as `int` have indeterminate values until set. Copying through allocation and element assignment requires default construction and copy assignment of `T`. The source targets C++98 and uses raw array ownership in this exercise.

## Function and Template Reference

| Declaration | Role |
| --- | --- |
| `template <typename T> void swap(T& a, T& b)` | Exchange arbitrary copyable values. [Definition](ex00/WhatEver.hpp) |
| `const T& min(const T& a, const T& b)` and `const T& max(const T& a, const T& b)` | Select one operand by reference. [Definition](ex00/WhatEver.hpp) |
| `void iter(T *array, size_t length, void (*func)(T&))` | Traverse with a mutable callback. The const overload uses `const T*` and a const-reference callback. [Definition](ex01/Iter.hpp) |
| `Array(const Array& other)`, `Array& operator=(const Array& other)` | Create an independent owned buffer on success. [Definition](ex02/Array.tpp) |
| `T& operator[](size_t index)`, `const T& operator[](size_t index) const` | Check the bound and return an element reference. [Declaration](ex02/Array.hpp) |

## Build and Usage

`ex00` builds `WhatEver`, `ex01` builds `Iter`, and `ex02` builds `Array`. Each directory includes its source driver and Makefile.

```sh
make -C ex02
./ex02/Array
```

## Testing and Verification

All three exercises were reviewed statically. Successful-path ownership, bounds and template requirements were traced from definitions and drivers. Compilation, exception behavior and leak checking remain unverified.

## Known Limitations

- Freeing the destination array before allocation means allocation failure can leave a dangling address. If element assignment throws during copy construction, the unfinished object does not run its destructor, so its allocated buffer can leak.
- `Iter.hpp` uses unqualified `size_t` without including its dependency, and the supplied driver includes `<iostream>` first. The template accepts function pointers and assumes valid range metadata.
- `Array<T>` does not value-initialize scalar elements, and references into it are invalidated by replacement of its storage.

## Resources

[Generic operations](ex00/WhatEver.hpp) · [Callback traversal](ex01/Iter.hpp) · [Array backing storage](ex02/Array.tpp) · [Collection](../README.md)

## Author

**Eren Yıldız** (`eryildiz`).
