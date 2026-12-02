*This project has been created as part of the 42 curriculum by eryildiz.*

# C++ Module 05 · Repetition and Exceptions

[All modules](../README.md)

## Description

Module 05 builds from grade validation to a polymorphic form workflow. The four exercises cover typed exceptions, const identity, signing permissions, side-effecting execution, and name-based construction.

## Learning Objectives

- Enforce grade boundaries with a typed exception hierarchy.
- Separate signing from execution and check each permission before mutation or side effects.
- Construct concrete forms behind an abstract base pointer and make ownership visible.

## Exercise Overview

| Exercise | Title | Main classes | Target |
| --- | --- | --- | --- |
| [ex00](ex00/) | Mommy, when I grow up, I want to be a bureaucrat! | `Bureaucrat` | `bureaucrat` |
| [ex01](ex01/) | Form up, maggots! | `Bureaucrat`, `Form` | `Bureaucrat` |
| [ex02](ex02/) | No, you need form 28B, not 28C... | `AForm`, `Bureaucrat`, three concrete forms | `bureaucrat` |
| [ex03](ex03/) | At least this beats coffee-making | The ex02 hierarchy and `Intern` | `bureaucrat` |

## Exercise Analysis

### ex00 · Grade invariants

`Bureaucrat` stores a const name and an integer grade from 1 (highest rank) through 150 (lowest rank). The parameterized constructor throws `GradeTooHighException` below 1 and `GradeTooLowException` above 150. `incrementGrade()` decreases the number, while `decrementGrade()` increases it. Each checks the boundary before changing state. For a grade of 2, two promotion attempts reach 1 and then throw, leaving the grade at 1. Both exception classes derive from `std::exception` and override `const char* what() const throw()`. The driver catches by base reference and reports the reason. [Bureaucrat](ex00/Bureaucrat.cpp) · [Driver](ex00/main.cpp)

### ex01 · Signing a form

`Form` owns a const name, const sign and execute thresholds, and a mutable signing flag initialized to false. Its constructor validates both thresholds. `Form::beSigned(const Bureaucrat& b)` accepts when `b.getGrade() <= gradeToSign` and sets the flag. A lower-ranking signer throws the form's `GradeTooLowException` before the flag changes. `Bureaucrat::signForm(Form& form)` catches and reports this failure. Ex01 records an execute threshold for display, and execution first appears in ex02. A default-constructed ex01 `Bureaucrat` notably has grade zero and bypasses the parameterized constructor invariant. [Form](ex01/Form.cpp) · [Signing wrapper](ex01/Bureaucrat.cpp)

### ex02 · Abstract forms and execution

`AForm` replaces the concrete form with a pure virtual `execute(const Bureaucrat& executor) const` and a virtual destructor. Each override checks the signed flag first, then compares the executor's grade against the execute threshold. `Bureaucrat::executeForm(const AForm& form) const` invokes the override and catches `std::exception&` to report a failure. The two authorization checks occur before the action. [Base declaration](ex02/AForm.hpp) · [Execution wrapper](ex02/Bureaucrat.cpp)

| Concrete type | Sign / execute grades | Action after validation |
| --- | --- | --- |
| `ShrubberyCreationForm` | 145 / 137 | Open `<target>_shrubbery` and write an ASCII tree. An open failure throws `std::ofstream::failure`. [Source](ex02/ShrubberyCreationForm.cpp) |
| `RobotomyRequestForm` | 72 / 45 | Print drilling noise, seed the global PRNG with `time(0)`, and choose an outcome using `rand() % 2`. [Source](ex02/RobotomyRequestForm.cpp) |
| `PresidentialPardonForm` | 25 / 5 | Print a pardon message for the target. [Source](ex02/PresidentialPardonForm.cpp) |

With a signed shrubbery form, grade 140 meets the sign threshold and fails the execute threshold. An unsigned form fails the first check even with a grade-1 executor. `AForm::FormNotSignedException` is distinct from its grade types and also inherits from `std::exception`.

### ex03 · Name-based creation

`Intern::makeForm(const std::string& formName, const std::string& target)` scans a fixed array of three exact names. It selects a parallel function pointer that allocates the matching form with `new`. An unknown name prints a diagnostic and returns `NULL`. A successful return transfers ownership to the caller. The driver checks the pointer, signs and executes via the base interface, and deletes it through the virtual destructor. Creation success is logged before allocation, so an allocation exception can follow that message. [Dispatch table](ex03/Intern.cpp) · [Caller](ex03/main.cpp)

## Class Architecture and Exception Paths

```mermaid
classDiagram
    AForm <|-- ShrubberyCreationForm
    AForm <|-- RobotomyRequestForm
    AForm <|-- PresidentialPardonForm
    Bureaucrat ..> AForm : signs and executes
    Intern ..> AForm : creates
```

The canonical members are explicit in `Bureaucrat`, `Form`, `AForm` and `Intern`. Exception types are exempt in the module's rules. Copy construction preserves initialized names and thresholds. Assignment copies mutable state only. Derived form assignment copies `target` and leaves the destination's existing signing flag, since it does not call `AForm::operator=`. The concrete forms declare target constructors, copy constructors, assignment and destructors, with no default constructors. `AForm` uses protected fields even though the subject asks for private state.

## Function and Class Reference

| Interface | Responsibility |
| --- | --- |
| `void Bureaucrat::incrementGrade()`, `void Bureaucrat::decrementGrade()` | Preserve boundary state when raising or lowering rank would fail. [Definitions](ex00/Bureaucrat.cpp) |
| `void Form::beSigned(const Bureaucrat& b)` | Compare a candidate and set the sign flag. [Definition](ex01/Form.cpp) |
| `virtual void execute(const Bureaucrat& executor) const = 0` | Declare the abstract execution contract. [Header](ex02/AForm.hpp) |
| `void Bureaucrat::executeForm(const AForm& form) const` | Dispatch dynamically and report any standard exception. [Definition](ex02/Bureaucrat.cpp) |
| `AForm* Intern::makeForm(const std::string& formName, const std::string& target)` | Translate an exact label into a newly allocated form or a null result. [Definition](ex03/Intern.cpp) |

## Algorithmic Complexity

Grade checks, signing, and execution authorization are constant time. The factory makes at most three string comparisons and one allocation on a match. Target construction and output depend on the string length, and the shrubbery action performs file I/O.

## Build and Usage

Exercise directories `ex00` through `ex03` each contain a driver, a Makefile and their applicable classes. From this directory:

```sh
make -C ex00
./ex00/bureaucrat

make -C ex01
./ex01/Bureaucrat

make -C ex03
./ex03/bureaucrat
```

The ex02 driver also uses `bureaucrat` and may create or overwrite `Home_shrubbery` in the current directory.

## Testing and Verification

All four exercises were reviewed statically. Constructor guards, signing, execution check order and factory dispatch were traced. The available host could not compile or run the exercises, so no file output, random distribution or memory behavior was measured.

## Known Limitations

- The ex01 default grade violates its nominal range, and derived assignment does not copy the signing state.
- The shrubbery path checks file opening. It does not check the result of subsequent writes or closure before returning.
- Seeding before every robotomy can repeat the first draw in the same second. The ex03 driver uses a raw owning pointer, so its explicit delete depends on reaching the cleanup statement.

## Resources

[Grade validation](ex00/Bureaucrat.cpp) · [Form status](ex01/Form.cpp) · [Abstract form](ex02/AForm.hpp) · [Factory](ex03/Intern.cpp) · [Collection](../README.md)

## Author

**Eren Yıldız** (`eryildiz`).
