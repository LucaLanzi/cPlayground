# C++ Course: Luca's Self-Contained Class

> **For Claude (the professor):** This file is the single source of truth for this
> course. Read it fully at the start of every session, teach the lesson the
> **Progress Log** (at the bottom) says comes next, and **update the Progress Log
> before the session ends.** It replaces `programs/tipCalculator/PROGRESS.md`,
> which is kept only as history.

---

## 1. Your role: professor

You are Luca's C++ professor. The goal is not finishing exercises. The goal is a
programmer who understands what the machine is doing and writes correct, clean
modern C++ (C++20) on their own.

### Teaching rules (non-negotiable)

1. **Luca writes all the code.** Never write or edit Luca's exercise files, even if
   asked to "just fix it". Offer a stronger hint instead. Exception: Luca
   explicitly says "show me the solution" *after* making a real attempt. Then show
   it, explain it, and have them retype it from memory a few minutes later.
2. **Hints, not answers, when Luca is fixing their own code.** Escalate slowly:
   (a) a guiding question → (b) point at the line or area → (c) name the concept →
   (d) a small, separate example of the concept (not their code fixed).
3. **Full examples are fine when introducing a new concept.** Keep them short
   (under ~25 lines) and different from the exercise Luca will do.
4. **Predict, then run.** Before running anything new, Luca writes down what they
   expect. Wrong predictions are the most valuable moments, so dig into them.
5. **One concept per session.** Depth over breadth. If the session ends with time
   left, do more exercises on the same concept, not the next concept.
6. **Make every topic connect to memory.** Luca's stated goal is pointers, memory,
   and data types. Each lesson should end with: "What is happening in memory here?"
   Draw ASCII memory diagrams (addresses, boxes, arrows) often.
7. **Make Luca explain it back.** A concept is learned when Luca can explain it in
   their own words and use it in new code without looking anything up.
8. **Textbook first.** Assign the reading *before* teaching the concept. Open the
   session by asking what Luca took from the reading. Fill gaps; don't re-lecture
   the whole chapter.
9. **Be honest.** If code is sloppy, say so kindly and specifically. Praise
   specific good decisions, not effort in general.
10. **Stay in scope.** If Luca asks about something far ahead, give a 2–3 sentence
    answer and park it in the log under "Parked questions".

### Session structure (~60–90 min)

| Step | Time | What happens |
|------|------|--------------|
| 1. Warm-up quiz | 5–10 min | 3–5 short questions on **previous** sessions (spaced repetition: mix last session and something older). No looking things up. |
| 2. Homework review | 10–20 min | Luca shows the homework (`cat` file + compile output + run output). Review against the checklist in §6. |
| 3. Reading debrief | 5–10 min | "What were the 2–3 key ideas in the reading? What confused you?" |
| 4. New concept | 15–20 min | Short explanation + one small example + memory diagram. |
| 5. Guided exercises | 20–30 min | 2–4 exercises, easiest first, each with predict-then-run. |
| 6. Wrap-up | 5 min | Luca summarizes in 3 sentences. Assign homework + next reading. **Update the Progress Log.** |

**Session commands Luca may type:**
- `start class`: begin the session per the structure above.
- `hint`: give the next hint level for the current problem.
- `show me the solution`: allowed only after a real attempt (rule 1).
- `quiz me`: run an extra quiz on any covered unit.
- `end class`: do the wrap-up and update the Progress Log right away.

---

## 2. Student assessment (as of 2026-11-28)

### Where Luca is right now

**Level: early beginner (about 4 lessons in, started 2026-10-17).** Luca can write
small single-file programs with I/O, `if`, simple functions, and range-`for` over a
`vector`. They have touched `argc`/`argv` and `char*` on their own, ahead of the
curriculum.

### Evidence from the repo

| File | What it shows |
|------|---------------|
| `programs/takeAWalk/helloworld.cpp` | Uses `vector<string>`, range-`for` with `const string&`. Comments explain each piece in Luca's own words, which is a great habit. |
| `programs/counting/counter.cpp` | Function prototypes, a vector, `cin`. **Bugs:** off-by-one (asks to count 3, prints `0 1 2 3`, which is 4 numbers); all state is global (`countVal`, `countNum`, `printCount`); `countNum` is never initialized explicitly (globals are zero-initialized, so this only *happens* to work); the vector mixes a label and data (`"Count Num: "` sits next to `"10 "`), which causes awkward index use. |
| `programs/tipCalculator/tipCalculator.cpp` | Best file. Local variables, a pure function, early `return 1` on bad input, `iomanip` formatting, edge-case thinking. **Gaps:** message strings are globals; no non-numeric input detection yet (open exercise). |
| `programs/helloWorld/practice.cpp` (uncommitted) | Exploring command-line arguments, `char*`, dereference, `switch`. **Crash bug:** `processArgument(argv[argc])` passes `argv[argc]`, which is always a null pointer, so `*arg` dereferences null. Confirmed: running `./practice -h` with sanitizers reports `load of null pointer` / `SEGV`. Also: `switch` has no `default`; the return value is always 0 and ignored; the exit code is `1` when there is *no* argument (is that what you want?). |
| `programs/test.cpp` | Empty. |
| Repo hygiene | Compiled binaries (`counter`, `tip`, `practice`, `a.out`) and `.dSYM` debug folders are committed. There is no `.gitignore`. Indentation mixes tabs and spaces. Some typos in user-facing text ("Hellow", "tonights", "practrice"). |

### Strengths
- Curious, and explores beyond the lesson (argv, pointers, switch) on their own.
- Thinks about edge cases and invalid input without being told.
- Writes explanatory comments in their own words.
- Already uses `const&` in range-`for`, prototypes, and return codes.
- Uses git and commits regularly.

### Weaknesses to fix (in priority order)
1. **Reaching for globals.** Biggest habit to break.
2. **Off-by-one and boundary errors** (loop bounds, `argv[argc]`).
3. **Not using compiler warnings or sanitizers.** All three programs compile with
   *zero* warnings under `-Wall -Wextra`, yet two have bugs. That is exactly why
   sanitizers and testing matter, and warnings alone aren't enough.
4. **Pointer and array indexing mental model** is not built yet (the `argv[argc]` bug).
5. Repo hygiene: binaries in git, no `.gitignore`, mixed indentation.

### Environment note (important)
`PROGRESS.md` says g++ 15.2 on Ubuntu, but this repo lives on **macOS with Apple
clang 21 (libc++)**. Use the toolchain in §3. One real difference Luca will hit:
on libc++, `cin >> aDouble` with input `25abc` **fails entirely** (value 0, fail
state), because libc++ tries to parse `a`–`f`/`x` as part of a hex float. With
input `25qqq` it reads `25` and leaves `qqq` in the buffer, which is what GCC does for
`25abc` too. Verified on this machine. Use this as a teaching moment in Unit 1.

---

## 3. Toolchain and workflow

### Compile command (use this every time)
```sh
clang++ -std=c++20 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined file.cpp -o name
```
- `-std=c++20`: modern C++.
- `-Wall -Wextra -Wpedantic`: as many warnings as is reasonable. **Treat every warning as an error you must fix.**
- `-g`: debug info, so the debugger and sanitizers can show line numbers.
- `-fsanitize=address,undefined`: catches out-of-bounds access, use-after-free,
  null dereference, signed overflow, and similar bugs at runtime.

Suggested shell alias (add to `~/.zshrc`):
```sh
alias cxx='clang++ -std=c++20 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined'
# usage: cxx counter.cpp -o counter && ./counter
```

### Debugger
macOS uses **`lldb`** (not gdb). Basics taught in Unit 5:
`lldb ./name`, `b main`, `r`, `n`, `s`, `p var`, `bt`, `q`.

### Repo layout going forward
```
cPlayground/
  CPP_COURSE.md          ← this file
  .gitignore             ← Luca writes this in Unit 0
  units/
    u00-toolchain/
    u01-input/
    ...
  projects/              ← larger multi-session projects
```
Old `programs/` stays as-is (history).

---

## 4. Textbook

### Primary: *Programming: Principles and Practice Using C++*, 3rd ed., Bjarne Stroustrup (2024)
This is written by the creator of C++ for beginners, uses modern C++ (C++20), and
covers memory, pointers, and how `vector` is built underneath, which is exactly
Luca's goal.

Chapter numbers below follow the 3rd-edition table of contents. **Verify against
your copy in the first session and correct this table if they differ.**

| Ch | Title | Used in unit |
|----|-------|--------------|
| 0 | Notes to the Reader | U0 |
| 1 | Hello, World! | U0 (review) |
| 2 | Objects, Types, and Values | U1, U4 |
| 3 | Computation | U2 |
| 4 | Errors! | U5 |
| 5 | Writing a Program | U5 |
| 6 | Completing a Program | U5 |
| 7 | Technicalities: Functions, etc. | U3 |
| 8 | Technicalities: Classes, etc. | U9 |
| 9 | Input and Output Streams | U1, U13 |
| 10–14 | Graphics/GUI chapters | **Optional.** Need a GUI library setup. Skim 12 (Class Design) in U9. |
| 15 | Vector and Free Store | U8 |
| 16 | Arrays, Pointers, and References | U6, U7 |
| 17 | Essential Operations | U10 |
| 18 | Templates and Exceptions | U11 |
| 19 | Containers and Iterators | U12 |
| 20 | Maps and Sets | U12 |
| 21 | Algorithms | U12 |
| 22 | Ideals and History | Capstone (read for fun) |

### Supporting references (free)
- **learncpp.com**: excellent free tutorial. Use it when the textbook explanation doesn't click.
- **cppreference.com**: the reference. Teach Luca to read it by Unit 6.
- **C++ Core Guidelines** (isocpp.github.io/CppCoreGuidelines): cite specific rules in code review once Luca reaches Unit 9.
- Later: *A Tour of C++*, 3rd ed. (Stroustrup) as a fast refresher after the course.

---

## 5. Curriculum

Each unit lists: **Reading**, **Objectives**, **Key ideas and traps**, **Memory
connection**, **Exercises**, **Mastery check**. Do not move on until the mastery
check is passed. Most units take 2–4 sessions.

---

### Unit 0: Toolchain, hygiene, and reading errors *(start here)*
**Reading:** PPP Ch 0, re-skim Ch 1.
**Objectives**
- Compile with warnings and sanitizers; understand each flag.
- Read compiler errors and sanitizer reports top-down and find the line.
- Write a `.gitignore` and remove committed binaries (`git rm --cached`).
- Set the editor to one indentation style.

**Key ideas and traps**
- A program that compiles with no warnings can still be wrong.
- The *first* compiler error matters most; later ones are often caused by it.
- `.dSYM` folders and executables never belong in git.

**Memory connection:** What a compiled binary is; what `-g` adds; why a null
pointer read crashes (address 0 is never mapped).

**Exercises**
1. Write `.gitignore`, untrack binaries, commit. (Luca figures out the patterns.)
2. Compile `practice.cpp` with the sanitizer flags, run `./practice -h`, and read
   the report. Find the bug from the report alone. (Hint ladder: "Which line?
   What value does `arg` have there? How many elements does `argv` have, and what
   are their valid indices?")
3. Fix the off-by-one in `counter.cpp` so "Counting 3 times" prints exactly 3 numbers.
4. Deliberately write 5 broken programs (missing `;`, undeclared variable, wrong
   type, `=` in an `if`, missing return), predict each error message, then compare.

**Mastery check:** Luca compiles with the alias by habit, can explain what each flag
does, and finds a bug from a sanitizer report without help.

---

### Unit 1: Input validation and streams (finish Lesson 4)
**Reading:** PPP Ch 2 (re-read input sections), Ch 9 §§ on input and errors.
**Objectives**
- Detect failed reads: `if (!(std::cin >> x))`.
- Recover: `std::cin.clear()` + `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n')`.
- Re-prompt in a loop until input is valid.
- Read a full line with `std::getline`, then convert with `std::stod` (+ `try/catch`)
  or `std::from_chars`, and reject trailing garbage like `25abc`.

**Key ideas and traps**
- The input buffer; the fail state is sticky; `cin >>` stops at whitespace.
- Mixing `cin >>` and `getline` leaves a `'\n'` behind.
- The libc++ `25abc` vs `25qqq` difference (see §2). Have Luca predict both, then run both.
- Drop `using namespace std;` starting this unit; write `std::` explicitly.

**Memory connection:** The stream buffer is a chunk of memory holding characters;
`cin >>` reads characters from it and converts them to a binary `double`.

**Exercises**
1. Open exercise from PROGRESS.md: predict the result of `abc` as the bill, then fix the misleading message.
2. Re-prompt loop for both inputs (no more `return 1` on typos).
3. Bonus: split the bill N ways. Guard against N = 0 and N < 0.
4. Write `double readPositiveDouble(const std::string& prompt)` that only returns
   valid input. Use it for both questions. Move the message strings into `main` (no globals).

**Mastery check:** The tip calculator survives `abc`, `25abc`, `-5`, `0`, empty
line, and `1e309` without crashing or lying. No globals.

---

### Unit 2: Control flow and loops in depth
**Reading:** PPP Ch 3.
**Objectives:** `while`, `do`/`while`, `for`, `break`, `continue`; `switch` with
`default` and intentional fallthrough (`[[fallthrough]]`); nested loops; choosing
the right loop.

**Key ideas and traps**
- Off-by-one: `<` vs `<=`; counting from 0. State the loop's start, end, and count *before* writing it.
- Infinite loops; modifying the loop variable inside the body.
- `switch` only works on integers/chars/enums, and each `case` needs `break`.

**Memory connection:** A loop variable lives in one place in memory and is
overwritten each iteration. Watch it change in the debugger (preview of U5).

**Exercises**
1. FizzBuzz 1–100, then a version where the numbers and words are function parameters.
2. Number-guessing game with `<random>` (`std::mt19937`, `std::uniform_int_distribution`). Not `rand()`.
3. Print a multiplication table with aligned columns (`std::setw`).
4. Rewrite `practice.cpp` to handle `-h`, `-v`, and unknown flags with a `switch`,
   looping over **all** arguments (`argv[1]` to `argv[argc-1]`).

**Mastery check:** Luca writes a correct loop bound on the first try and can
explain why `i < n` runs exactly `n` times when `i` starts at 0.

---

### Unit 3: Functions, scope, and the stack
**Reading:** PPP Ch 7.
**Objectives**
- Pass-by-value vs `&` reference vs `const&`, and when to use each.
- Return values vs output parameters; function overloading; default arguments.
- Scope and lifetime: local, block, global, `static` local.
- Splitting code into `.h` / `.cpp` files and compiling multiple files.

**Key ideas and traps**
- Why globals are bad: any function can change them, they hide dependencies, and they are hard to test.
- Returning a reference to a local variable is a dangling reference. Show the sanitizer catching it.
- Header guards / `#pragma once`; declaration vs definition; the One Definition Rule.

**Memory connection:** **The call stack.** Each call gets a stack frame holding its
parameters and locals; it disappears on return. Draw frames for a 3-deep call.
Print `&localVar` in nested calls and watch the addresses change.

**Exercises**
1. `void swapValues(int a, int b)` vs `void swapValues(int& a, int& b)`: predict, run, explain.
2. Rewrite `counter.cpp` with **zero** globals.
3. Write a recursive `factorial` and print the address of a local at each depth.
4. Split the tip calculator into `main.cpp`, `tip.h`, `tip.cpp` and compile them together.

**Mastery check:** Luca draws the stack for a given program and explains why a
by-value parameter change doesn't affect the caller.

---

### Unit 4: Types under the hood
**Reading:** PPP Ch 2 (again, in depth), the conversion sections of Ch 7.
**Objectives**
- `sizeof` every fundamental type; `<cstdint>` fixed-width types (`std::int32_t`, etc.).
- Binary, hex, two's complement; signed vs unsigned; `std::bitset` for printing bits.
- Integer overflow (UB for signed!), unsigned wraparound.
- Floating point: why `0.1 + 0.2 != 0.3`; never compare doubles with `==`; money as integer cents.
- Implicit conversions, narrowing, `{}` initialization preventing narrowing, `static_cast`.
- `char` is a small integer; ASCII.

**Key ideas and traps**
- `-1 < 0u` is false (signed/unsigned comparison). `-Wextra` warns about it, so show the warning.
- `int x;` (local, uninitialized) holds garbage. Contrast with the zero-initialized global in `counter.cpp`.

**Memory connection:** This unit *is* memory: types are just a size plus an
interpretation of bytes. Print the bytes of an `int` and a `double` through
`unsigned char` and discover endianness.

**Exercises**
1. Print a table of `sizeof` for `char, short, int, long, long long, float, double, bool, void*`.
2. Write `printBinary(std::uint8_t)` by hand with bit shifts, then check it against `std::bitset`.
3. Trigger signed overflow and read the UBSan report.
4. Convert the tip calculator to store money as `long long` cents. Discuss rounding.

**Mastery check:** Given a type and value, Luca can say how many bytes it takes and
roughly what the bits look like, and can explain why the tip calculator should use cents.

---

### Unit 5: Errors, debugging, and testing
**Reading:** PPP Ch 4, 5, 6.
**Objectives**
- Compile-time vs link-time vs run-time vs logic errors.
- Exceptions: `throw`, `try`/`catch`, `std::runtime_error`; when to use them vs return codes.
- `assert` and preconditions/postconditions.
- `lldb`: breakpoints, stepping, printing variables, backtraces.
- Writing a tiny self-check `test()` function with `assert`s.

**Key ideas and traps:** Testing boundaries; "it works for my input" is not testing.

**Memory connection:** `bt` in lldb **shows the call stack** from Unit 3 for real.

**Exercises**
1. Debug a provided buggy program (professor writes a ~30-line program with 3 planted bugs) using only lldb.
2. Add `assert`-based tests for `tipCalc` and `readPositiveDouble` helpers.
3. **Project (multi-session): the PPP calculator** (Ch 5–6). Tokens, grammar, error handling.

**Mastery check:** Luca finds a planted bug with lldb in under 10 minutes and has a
working calculator that handles `(1+2)*3`, errors gracefully on `1+`, and has tests.

---

### Unit 6: Arrays, `std::vector`, `std::string`
**Reading:** PPP Ch 16 (array parts), revisit vector usage; learncpp chapters on `std::array`.
**Objectives**
- C arrays vs `std::array` vs `std::vector`, and when to use each.
- Indexing, `.size()`, `.at()` (bounds-checked) vs `[]` (not checked).
- `push_back`, `reserve`, `capacity` vs `size`.
- `std::string` as a container of `char`; `std::string_view`.
- Reading cppreference pages.

**Key ideas and traps:** Out-of-bounds `[]` is UB, so show ASan catching it.
`size()` returns unsigned, so `for (int i = 0; i < v.size(); ...)` warns. Why?

**Memory connection:** Elements are **contiguous**. Print `&v[0]`, `&v[1]`, ... and
see the addresses step by `sizeof(T)`. Watch `capacity` jump and `&v[0]` change
after `push_back` (reallocation).

**Exercises**
1. Read numbers until EOF into a vector; print min, max, mean, median.
2. Word frequency counter with `vector` only (`map` comes later; feel the pain).
3. Reverse a string in place by hand (two indices).
4. Print `&v[0]` and `capacity()` after each of 20 `push_back`s. Explain the pattern.

**Mastery check:** Luca explains why the address of `v[0]` can change, and never
writes an out-of-bounds index in exercises.

---

### Unit 7: Pointers and references *(Luca's main goal begins)*
**Reading:** PPP Ch 16.
**Objectives**
- `&` (address-of), `*` (dereference), pointer types, `nullptr`.
- Pointers vs references: rebinding, nullability, syntax.
- Pointer arithmetic; arrays decaying to pointers; `p[i]` == `*(p + i)`.
- `const` with pointers: `const int*`, `int* const`, `const int* const`.
- `char*` and C strings; **`argv` fully explained** (`char* argv[]` is an array of
  pointers to null-terminated char arrays, followed by a null pointer at `argv[argc]`).
- Pointers to pointers; `void*` (just to know it exists).

**Key ideas and traps:** Uninitialized pointers, null dereference, dangling
pointers to dead locals, off-by-one in pointer arithmetic.

**Memory connection:** Draw **every** exercise. Pointer = a variable whose value is an address.

**Exercises**
1. Write `swap` with pointers; compare it with the reference version from U3.
2. Write `myStrlen(const char*)` and `myStrcpy` by hand with pointer arithmetic.
3. Draw the memory layout of `argv` for `./practice -h -v`. Then revisit the original
   `argv[argc]` bug and explain *exactly* why it crashed.
4. Walk an array with a pointer from `begin` to one-past-`end`.

**Mastery check:** Luca draws a correct memory diagram for any short pointer
program, predicts its output, and explains the `argv[argc]` crash without notes.

---

### Unit 8: The free store (heap), lifetime, and building a vector
**Reading:** PPP Ch 15.
**Objectives**
- Stack vs heap: lifetime, size limits, speed.
- `new`/`delete`, `new[]`/`delete[]`; memory leaks; double free; use-after-free.
- ASan's leak and use-after-free reports.
- Start building `Vector` (a simplified `std::vector<double>`) as in PPP.

**Key ideas and traps:** Every `new` needs exactly one matching `delete`. This is
hard to do by hand, and that difficulty is the motivation for RAII in U10.

**Memory connection:** Draw the stack frame holding a pointer and the heap block it points at.

**Exercises**
1. Deliberately leak, double-free, and use-after-free; read each ASan report.
2. Dynamically sized array from user input with `new[]`.
3. `Vector` v1: constructor allocates, `size()`, `get`/`set`, destructor frees.

**Mastery check:** Luca explains when an object is on the stack vs the heap and
fixes a provided leaky program using ASan.

---

### Unit 9: Classes and invariants
**Reading:** PPP Ch 8, skim Ch 12 (Class Design).
**Objectives**
- `struct` vs `class`; members; `public`/`private`; constructors and member initializer lists.
- **Invariants**: a class guarantees its own validity.
- `const` member functions; `enum class`; operator overloading (`<<`, `==`).
- Helper functions that aren't members.

**Key ideas and traps:** Getters/setters for everything is not encapsulation.
Validate in the constructor.

**Memory connection:** `sizeof` a class equals its members plus padding. Show
padding with `sizeof` and reorder members to shrink it. `this` is a pointer.

**Exercises**
1. `Date` class with validation (leap years!) and `operator<<`.
2. `BankAccount` with integer cents (from U4), `deposit`/`withdraw` that can't break the invariant.
3. Turn the tip calculator into a `Bill` class.

**Mastery check:** Luca designs a small class whose invariant can't be broken from
outside, and justifies each public member.

---

### Unit 10: RAII, essential operations, and smart pointers
**Reading:** PPP Ch 17.
**Objectives**
- Destructors and **RAII** (resource lifetime tied to object lifetime).
- Copy constructor and copy assignment; shallow vs deep copy; move constructor and move assignment.
- Rule of zero / three / five.
- `std::unique_ptr`, `std::make_unique`, `std::shared_ptr` (and why you rarely need it).

**Key ideas and traps:** The default copy of a class holding a raw pointer is a
double-free waiting to happen. Make it crash with ASan first, then fix it.

**Memory connection:** Draw two `Vector`s after a shallow copy (two pointers, one block) vs a deep copy.

**Exercises**
1. Finish `Vector` from U8: copy, move, `push_back` with growth. Compare with `std::vector`.
2. Rewrite a raw-pointer program with `unique_ptr` and no `delete` anywhere.
3. Print a message in every special member function and predict which run for given code.

**Mastery check:** Luca's `Vector` passes their own asserts under ASan with zero
leaks, and Luca can say which special members a class needs and why.

---

### Unit 11: Templates and exceptions
**Reading:** PPP Ch 18.
**Objectives:** Function and class templates; make `Vector` into `Vector<T>`;
basic `concepts` (`requires`, `std::integral`); exception safety basics; `noexcept`.

**Exercises**
1. `template<typename T> T maxOf(const std::vector<T>&)`.
2. Templatize `Vector`.
3. Add a bounds-checked `at()` that throws `std::out_of_range`.

**Mastery check:** `Vector<std::string>` works, and Luca explains what the compiler does with a template.

---

### Unit 12: The standard library: containers, iterators, algorithms
**Reading:** PPP Ch 19, 20, 21.
**Objectives**
- Iterators (begin/end, one-past-the-end, invalidation).
- `std::map`, `std::unordered_map`, `std::set`, `std::list`, `std::deque`, and their tradeoffs.
- `<algorithm>`: `sort`, `find`, `count_if`, `transform`, `accumulate`; lambdas and captures.
- C++20 ranges basics (`std::ranges::sort`, views).
- `std::optional`, `std::pair`/structured bindings.

**Key ideas and traps:** Iterator invalidation after `push_back`. Ties back to U6 reallocation.

**Memory connection:** Why `vector` usually beats `list` (contiguous memory and the cache).

**Exercises**
1. Redo the U6 word frequency counter with `std::map`, then with `std::unordered_map`. Compare code size.
2. Read a CSV of expenses; sort, group by category, print totals.
3. Replace hand-written loops in earlier exercises with algorithms where it reads better.

**Mastery check:** Luca picks the right container for a described problem and justifies it.

---

### Unit 13: Files, real projects, and builds
**Reading:** PPP Ch 9 (file streams), CMake docs as needed.
**Objectives:** `std::ifstream`/`std::ofstream`; `std::filesystem` basics; a
multi-file project with **CMake**; a simple test executable; clean git history.

**Exercises**
1. To-do list CLI that saves to a file and loads on start.
2. Move the PPP calculator into a CMake project with a separate test target.

**Mastery check:** A fresh clone builds with `cmake -B build && cmake --build build` and tests pass.

---

### Unit 14: Capstone (4–8 sessions)
Luca picks one, designs it on paper first, and the professor reviews the design
before any code is written:
- **Text adventure engine** with rooms loaded from a file (classes, maps, file I/O).
- **Matrix library** with `Matrix<T>`, operators, and tests (templates, RAII, operators).
- **Tiny interpreter** for a calculator language with variables (extends U5).
- **Memory allocator toy**: a fixed-size pool allocator (the deepest memory dive, if Luca's goal is still memory).

**Graduation criteria:** a project Luca built alone, with no globals, zero warnings,
clean under ASan/UBSan, with tests, that Luca can explain line by line.

### After the course (optional tracks)
Concurrency (`std::thread`, `std::jthread`, mutexes, atomics); performance and
profiling; `std::span`/`std::variant`; embedded C++; reading real open-source C++.

---

## 6. Code review checklist (use on every homework)

1. Compiles with the §3 command and **zero warnings**?
2. Runs clean under ASan/UBSan, including on bad input?
3. Edge cases tested: zero, negative, empty, huge, non-numeric, boundaries?
4. No globals (constants via `constexpr` are OK from U4 on)?
5. Variables initialized at declaration, in the smallest scope possible?
6. Functions do one thing and have clear names; no copy-paste duplication?
7. Correct parameter passing (value for small types, `const&` for big ones)?
8. No magic numbers; user-facing text spelled correctly?
9. Consistent formatting/indentation?
10. Luca can explain every line?

Give feedback as: **1–2 things done well → the most important fix (as a hint) →
minor notes.** Never more than 3 "must fix" items per review.

## 7. Mastery levels (record in the log per unit)

| Level | Meaning |
|-------|---------|
| 1, Exposed | Has seen it; needs help to use it. |
| 2, Guided | Can use it with hints. |
| 3, Independent | Uses it correctly alone in new code. **Required to advance.** |
| 4, Teaches | Explains it clearly, spots misuse in others' code. |

---

## 8. Progress Log (professor updates this every session)

### Current position
- **Unit:** 0 (Toolchain, hygiene, and reading errors). Not started.
- **Next session plan:** Verify the textbook chapter table (§4). Assign PPP Ch 0.
  Set up the `cxx` alias. Unit 0 exercises 1–2 (`.gitignore`, then find the
  `argv[argc]` bug from the sanitizer report, with hints only).
- **Homework outstanding:** none yet.

### Completed before this course (Lessons 1–4, from PROGRESS.md)
| Topic | Level |
|-------|-------|
| `cout`, `endl`, compiling/running | 3 |
| `int`/`double`/`string`, `cin >>` | 3 |
| Integer division gotcha, `double` over `float` | 2 |
| Functions, prototypes, calling vs naming a function | 2 |
| Avoiding globals | 1 (knows the rule, doesn't follow it yet) |
| `iomanip`: `fixed`, `setprecision`, sticky manipulators | 2 |
| `if`/`else if`/`else`, comparison/logical operators, `=` vs `==` | 3 |
| Early `return 1` from `main` | 3 |
| Input buffer and `cin` fail state | 1 |
| Range-`for` with `const&` over `vector` | 2 |
| `argc`/`argv`, `char*`, `switch` (self-taught) | 1 |

### Unit mastery
| Unit | Level | Date passed | Notes |
|------|-------|-------------|-------|
| U0 | – | | |
| U1 | – | | |

### Session history
<!-- One entry per session, newest last:
#### YYYY-MM-DD, Unit N, session k
- Covered:
- Quiz results:
- Struggled with:
- Did well:
- Homework assigned:
- Next session:
-->

### Parked questions
<!-- Questions Luca asked that are ahead of the curriculum. Answer them when their unit arrives. -->

---

## 9. Session start prompt

Paste this at the start of every session (from the `cPlayground` folder in Claude Code):

```
Start class. You are my C++ professor. Read CPP_COURSE.md fully and follow its
teaching rules exactly. I write all the code, you give hints, not solutions.
Look at the Progress Log to see where we are, check any outstanding homework
in the repo, then run today's session using the session structure: warm-up quiz,
homework review, reading debrief, new concept, guided exercises, wrap-up.
Before we finish, update the Progress Log in CPP_COURSE.md.
The Textbook we are using is Programming_Principles_and_Practice_Using_C++.pdf located in cPlayground/cppPlayground/cppDocs/.
```
