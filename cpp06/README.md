*This project has been created as part of the 42 curriculum by eryildiz.*

# C++ Module 06 · C++ Casts

[All modules](../README.md)

## Description

The exercises convert scalar representations, round-trip a live address through an integer, and identify a derived type through a polymorphic base. Each uses a different cast for a different contract.

## Learning Objectives

- Check a conversion's destination range before narrowing.
- Distinguish a numeric conversion from a pointer representation conversion.
- Interpret pointer and reference failure modes in runtime downcasts.

## Exercise Overview

| Exercise | Title | Implementation | Target |
| --- | --- | --- | --- |
| [ex00](ex00/) | Conversion of scalar types | Static converter with quoted-character, pseudo-literal, and numeric branches. | `Convert` |
| [ex01](ex01/) | Serialization | Convert `Data*` to `uintptr_t` and back. | `Serializer` |
| [ex02](ex02/) | Identify real type | Generate an `A`, `B`, or `C` and identify it with `dynamic_cast`. | `Identify` |

## Exercise Analysis

### ex00 · Scalar conversion

`ScalarConverter::convert(const std::string& literal)` has three ordered paths. Its constructors and destructor are private. The driver accepts one argument.

1. A three-byte token surrounded by single quotes is interpreted as the middle character. The function streams it and uses `static_cast` to print its integer, float, and double representations.
2. Six exact spellings are accepted as pseudo-literals. The code prints char and int as impossible and constructs text for floating output.
3. Otherwise `std::strtod` reads a double, and the function rejects it if the end pointer still points to a non-NUL character. The numeric path checks char against `[0,127]` and `std::isprint`, int against `INT_MIN` and `INT_MAX`, and float against `±FLT_MAX`. The char and int paths reject NaN. Float and double output use fixed formatting with one fractional digit. [Implementation](ex00/ScalarConverter.cpp)

For `42.75`, the int cast yields 42, while float and double formatting rounds to a single decimal place. Accepted range and printable-character checks are separate. A floating-to-integral cast truncates the fractional part for a representable result. Very small values can round to zero in the float cast or in formatted output.

The source delegates numeric syntax to `strtod` and does not check `errno` or whether any characters were consumed. An empty argument can enter the zero-value path. A regular float spelling such as `42.0f` fails the trailing-character check. The pseudo-literal code removes a trailing `f` even for `+inf` and `-inf`, so those spellings produce `+in` or `-in` in the double line. Overflow and underflow diagnostics are incomplete.

### ex01 · Address round trip

`Data` contains `std::string name` and `int age`. The driver creates one automatic `Data`. `Serializer::serialize(Data* ptr)` uses `reinterpret_cast<uintptr_t>(ptr)`, and `Serializer::deserialize(uintptr_t raw)` casts the integer back to `Data*`. The driver prints both addresses and reads the fields through the recovered pointer while the original object is alive. The integer carries an address representation. There is no encoding of field contents, allocation, or ownership transfer. [Data](ex01/Data.hpp) · [Casts](ex01/Serializer.cpp) · [Driver](ex01/main.cpp)

### ex02 · RTTI

`Base` has a virtual destructor. `A`, `B`, and `C` are empty public subclasses. `generate()` seeds the PRNG from the current time, selects one of the three with `rand() % 3`, and returns a heap object. The driver calls both identification overloads and deletes the object through `Base*`. [Base](ex02/Base.hpp) · [Driver](ex02/main.cpp)

| Form | Trial order | Mismatch |
| --- | --- | --- |
| `identify(Base* p)` | `dynamic_cast<A*>(p)`, then B and C | Null result. A null or unrecognized input prints no type label. |
| `identify(Base& p)` | Cast to A, B and C references in separate `try` blocks. | Failed reference cast throws. Each block catches with `catch (...)` before proceeding. |

No `typeid` or `<typeinfo>` dependency is used. Seeding in every `generate()` call can repeat choices within a second. The pointer and reference overloads both print the label if a trial succeeds. [Source](ex02/Identify.cpp)

## Design and Complexity

Static utility functions keep converter and serializer state out of the caller. Scalar work is linear in the input length aside from formatting costs. The address casts perform constant work. RTTI tries at most three types in a fixed hierarchy. The reference path uses exception handling on mismatches, which differs from the null-check path.

The Makefiles request C++98. `<stdint.h>` and `uintptr_t` require toolchain support, and availability of `std::isnan` under those flags is library-dependent.

## Function and Class Reference

| Interface | Role |
| --- | --- |
| `static void convert(const std::string& literal)` | Print four destination views of one input. [Header](ex00/ScalarConverter.hpp) |
| `static uintptr_t serialize(Data* ptr)`, `static Data* deserialize(uintptr_t raw)` | Convert a pointer representation in both directions. [Header](ex01/Serializer.hpp) |
| `Base* generate()`, `void identify(Base* p)`, `void identify(Base& p)` | Allocate a derived object and identify it through a base view. [Header](ex02/Identify.hpp) |

## Build and Usage

Each exercise has its own `main.cpp`, class headers and Makefile. Run `make -C ex00`, `make -C ex01`, or `make -C ex02`, then the corresponding target. For example:

```sh
make -C ex00
./ex00/Convert 42.75
./ex00/Convert "'A'"
```

The ex00 usage diagnostic spells the executable `convert`. The actual Makefile target is `Convert`.

## Testing and Verification

All three exercises were reviewed statically. Branch selection, ranges, address ownership, and cast-failure behavior were derived from the source. No C++ executions or platform-specific pointer representations were observed.

## Known Limitations

Scalar syntax, pseudo-literal formatting and overflow reporting have the gaps above. An arbitrary integer or a stale address is outside the safe scope of the pointer round trip. RTTI detection has no fallback label and the reference path catches all exceptions inside each trial block.

## Resources

[Scalar conversion](ex00/ScalarConverter.cpp) · [Pointer conversion](ex01/Serializer.cpp) · [RTTI trials](ex02/Identify.cpp) · [Collection](../README.md)

## Author

**Eren Yıldız** (`eryildiz`).
