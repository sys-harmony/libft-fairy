<p align="center">
  <img src="assets/banner.svg" alt="libft-fairy: an exhaustive tester for 42's libft" width="100%">
</p>

<p align="center">
  <a href="https://github.com/sys-harmony/libft-fairy/actions/workflows/selftest.yml"><img alt="selftest" src="https://img.shields.io/github/actions/workflow/status/sys-harmony/libft-fairy/selftest.yml?branch=main&style=flat-square&label=selftest&labelColor=0d1117"></a>
  <img alt="42 subject v19.3" src="https://img.shields.io/badge/42_subject-v19.3-a21caf?style=flat-square&labelColor=0d1117">
  <img alt="Linux" src="https://img.shields.io/badge/platform-Linux-a21caf?style=flat-square&labelColor=0d1117&logo=linux&logoColor=white">
  <img alt="Bash 4.4+" src="https://img.shields.io/badge/Bash-4.4%2B-a21caf?style=flat-square&labelColor=0d1117&logo=gnubash&logoColor=white">
  <img alt="C" src="https://img.shields.io/badge/engine-C-a21caf?style=flat-square&labelColor=0d1117&logo=c&logoColor=white">
  <img alt="AddressSanitizer and Valgrind" src="https://img.shields.io/badge/memcheck-ASan_%2B_Valgrind-a21caf?style=flat-square&labelColor=0d1117">
  <img alt="runtime ~3 s" src="https://img.shields.io/badge/runtime-~3_s-a21caf?style=flat-square&labelColor=0d1117">
  <img alt="license MIT" src="https://img.shields.io/badge/license-MIT-a21caf?style=flat-square&labelColor=0d1117">
</p>

<p align="center"><sub>Parallel fork-per-test runner in C and Bash · fault injection through <code>--wrap</code> · one engine shared by four testers</sub></p>

A tester for 42's **libft** (subject v19.3, where the linked lists are mandatory). Every function swept against the libc, allocation sizes checked, each `malloc` failing in turn, AddressSanitizer and Valgrind, plus every check the subject asks for, in about 3 seconds.

One of four testers, with [printf-fairy](https://github.com/sys-harmony/printf-fairy), [gnl-fairy](https://github.com/sys-harmony/gnl-fairy) and [codexion-fairy](https://github.com/sys-harmony/codexion-fairy): same display, same verdicts, same engine.

**Under the hood:** a Bash driver checks the subject's rules while the test binaries build in parallel, then runs them on every core. Each test forks into its own process with a timeout, `-Wl,--wrap` makes `malloc` fail on demand, and AddressSanitizer and Valgrind reports come down to the faulty line of your code. One engine for the four testers, itself tested on every push against a reference project and known bugs.

## 🚀 Usage

Clone it inside your libft repository, then run it:

```bash
git clone https://github.com/sys-harmony/libft-fairy.git
./libft-fairy/run.sh          # failing tests only
./libft-fairy/run.sh -v       # every test
./libft-fairy/run.sh -x       # up to the first failure only
./libft-fairy/run.sh --log    # failing tests here, every test in libft-fairy/trace.log
```

The exit status is `0` when everything passed (warnings included), `1` otherwise, and `2` when the tester cannot run (a missing tool, an unknown option), so it fits in a script or a CI. Colors show on a terminal only, and never with `NO_COLOR` set: redirected to a file, the output is plain text.

`--log` writes a trace to `libft-fairy/trace.log`, or elsewhere with `--log=FILE`: what `-v` shows, without colors, under the date, the commits of the tester and of your project, the system, and the versions of `cc`, `valgrind` and `norminette`. One file to keep from a CI run or to show in an evaluation.

`-x` (or `--fail-fast`) stops at the first failure: the test that failed is shown, then the verdict; the steps after it do not run. A run takes seconds instead of minutes while you fix one thing at a time, but only a run without it gives the whole picture.

## 📊 Output

```
╔════════════════════════════════════════════╗
║               LIBFT-FAIRY 🧚               ║
╚════════════════════════════════════════════╝

📂 Files ................................ Done
📖 README ............................... Done
📝 Norm ................................. Done
📋 Prototypes ........................... Done
🔧 Makefile ............................. Done
📦 Build ................................ Done
🧼 Clean rules .......................... Done
🔍 Symbols .............................. Done
🔨 Test build ........................... Done
🧪 Tests .............................. Failed

── memory ────────────────────────────────────
[KO] ft_memmove: every overlap, both ways
     ↳ ft_memmove(buf + 1, buf + 0, 2): byte 2 is 0x80, expected 0x87

── strings ───────────────────────────────────
[KO] ft_strncmp: unsigned chars, past '\0', SIZE_MAX
     ↳ ft_strncmp("", "\x80", 1): got 128, expected a negative value
[WARN] ft_strlen(NULL)
     ⚠ does not crash where the libc does: undefined behaviour, either is fine

── new strings ───────────────────────────────
[KO] each malloc failing in turn: NULL, no crash
     ↳ ft_split("  Hello World  42 ", ' ') returned 0x29e7c4f0 when malloc #2 failed, expected NULL

── valgrind · 2 issues in 1 of 3 runs ────────
[KO] Invalid read of size 8
     ↳ seen in the tester (free_split), on memory your code handled
       0 bytes inside a block of size 40 free'd by free_tab (ft_split.c:25)
       in leak_tests
       tests: free_split
[KO] Invalid free() / delete / delete[] / realloc()
     ↳ seen in the tester (free_split), on memory your code handled
       0 bytes inside a block of size 40 free'd by free_tab (ft_split.c:25)
       in leak_tests
       tests: free_split
     full reports: libft-fairy/valgrind.log

🧹 Cleanup .............................. Done

╔════════════════════════════════════════════╗
║            OH NO... YOU FAILED!            ║
╚════════════════════════════════════════════╝

✘ Tests · 2/71 tests and 1/3 Valgrind runs failed · 3.12s
```

Only what did not pass is listed, each time with its reason: the call, what it gave and what was expected, a crash signal or a timeout. Tests are built with `-g`: what follows points to your file and line.

A failure whose reason repeats an earlier one is not shown again: the first one says in how many more tests it happened and names up to three of them. `-v` and the trace still show every test.

- An AddressSanitizer report comes in three lines: the error, the line of your code where it happens and its caller, and the memory involved: where the block was allocated or freed, or the variable overrun. A test that hits the same error as the one above says so in one line: one bug often fails many tests.
- Valgrind's findings come summed up, once per issue however many runs and tests hit it: what it is (a leak, an invalid read...), the line of your code where it starts, its callers there, and the runs and tests that showed it. At most five issues show, all of them with `-v`.
- The full reports are kept in `libft-fairy/sanitizer.log` and `libft-fairy/valgrind.log`, never printed: `-v` adds the tests that passed, not thousands of lines.

## ⚖️ Failures and warnings

A **failure** is a bug or a clear subject violation. A **warning** is something debatable: worth a look, maybe a question from your evaluator, never a failure; a test that only warns shows `[WARN]`, not `[KO]`. A working libft passes. Under the green or red verdict, a yellow line says so when there are warnings above, a failed run included.

`NULL` where a string or a list is expected is undefined behaviour, so these tests never fail. They warn when the function does not do what most expect:

- Part 1, where the libc crashes (`ft_strlen(NULL)`, `ft_memcpy(buf, NULL, 5)`...): a warning if yours does not crash
- Part 2 and 3 (`ft_strjoin(NULL, "a")`, `ft_lstclear(NULL, del)`, `f` or `del` NULL...): a warning if yours crashes

An empty list, though, is a valid list: `ft_lstsize(NULL)`, `ft_lstiter(NULL, f)` or `ft_lstmap(NULL, f, del)` must work.

Other warnings:

- `ft_lstmap` leaking the content `f` made when a node's `malloc` fails (most evaluations skip it)
- bugs that the results do not show and the subject does not mention: `ft_strncmp` reading past its `n` bytes, a signed overflow on `INT_MIN` or `INT_MAX`, a string function that calls `ft_strlen` for each character, `ft_lstmap` giving up when `f` returns `NULL`
- a public `ft_` function that is not in the subject: `static`, if it is a helper
- a README that does not look like the subject's description, project files git does not track, or deleted but still committed
- outside git, a `.c` with an active `main()` that the build does not use (a local test): left out of the checks, and named; a `main()` in a comment does not count, one left in a built source stays graded
- `norminette` or `valgrind` missing, `valgrind` or AddressSanitizer not working: that check did not run, and the tester says how to install or fix it

## 🧪 What is checked

| Step | What |
|---|---|
| 📂 Files | `Makefile`, `libft.h` and `ft_*.c` at the root, nothing else among the graded files (a local, untracked `main.c` is fine; outside git, a `.c` with an active `main()` that the Makefile does not name is left out); every `.c` compiled by `make` (unused files are forbidden); project files not committed, or deleted but still committed (warning) |
| 📖 README | there at the root of the repository (failure), with the italic first line, *Description*, *Instructions*, *Resources* and how AI was used (warnings). Any language goes: a translation is checked for its italics, its "42", its headings and its mention of AI; what a pattern cannot read surely is left to the evaluator |
| 📝 Norm | `norminette` on the graded files |
| 📋 Prototypes | the compiler checks `libft.h` against the 43 prototypes of the subject; no `restrict` |
| 🔧 Makefile | `$(NAME)`, `all`, `clean`, `fclean`, `re`; `cc -Wall -Wextra -Werror` on every compilation `make -n` shows; no `-std=c99`; `ar`, no `libtool`; no wildcard |
| 📦 Build | a build from scratch, then `make` again must not relink |
| 🧼 Clean rules | in a copy of the project: `make clean` removes every object (a warning if it removes `libft.a` too), `make re` rebuilds the library, `make fclean` leaves no object and no library; when a changed header rebuilds nothing, a line says so, without a warning: the subject does not ask for it |
| 🔍 Symbols | in every object of `libft.a`: the external functions each function may call (`malloc`, `free`, `write`, as the subject lists them), no global variable, no non-static helper, every function of the subject |
| 🧪 Tests | below |

**Part 1, against the libc:** `ft_is*`, `ft_toupper`, `ft_tolower` for every value from `EOF` to 255 (a class function must return 1); `ft_memset`, `ft_bzero`, `ft_memcpy` at 8 offsets and 0 to 40 bytes; `ft_memmove` for every overlap both ways; `ft_memchr`, `ft_strchr`, `ft_strrchr` for every `c` from -300 to 600; `ft_memcmp`, `ft_strncmp` on unsigned chars, past `'\0'`, up to `SIZE_MAX`; `ft_atoi` on spaces, signs, junk, `INT_MIN`, `INT_MAX`. `ft_strlcpy`, `ft_strlcat` and `ft_strnstr`, missing from glibc or too recent there, against what `snprintf` and `memmem` give, for every size. Buffers are compared whole, so a byte written past the end fails.

**Allocations:** `ft_calloc` zeroed, big enough, `NULL` on overflow, a pointer `free()` takes for 0; every returned string is checked against the size actually `malloc`'d, which catches the missing `+ 1`.

**Part 2:** `ft_substr` past the end, with `UINT_MAX` and `SIZE_MAX`; `ft_strjoin`, `ft_strtrim`; `ft_split` with delimiters in a row, `'\0'` and `\xff`, words and array sized right; `ft_itoa` around every power of 10; `ft_strmapi`, `ft_striteri` (index and address of each char); `ft_put*_fd` through a temp file, every byte for `ft_putchar_fd`.

**Part 3:** every list function on empty, single and longer lists, `del` and `f` calls counted and ordered, the source of `ft_lstmap` untouched.

**Outside the subject (warnings):** `ft_strncmp` on arrays without a `'\0'`; `ft_atoi`, `ft_itoa` and `ft_putnbr_fd` on `INT_MIN` and `INT_MAX` with the compiler's signed overflow check; every string function on 10,000 characters, in CPU time, where one `ft_strlen` per character costs 100 times a single pass; `ft_lstmap` with an `f` that returns `NULL`, a content like any other.

**`malloc` failing:** each allocating function runs with its 1st, then 2nd... `malloc` failing, until every allocation site has failed once: it must return `NULL` and, under Valgrind, leak nothing.

## 🔍 How it works

- Every test runs in its own process with a timeout: a crash or an infinite loop fails that test only, and the remaining timeouts shrink to 1 second. A test on undefined behaviour catches the crash itself.
- `-Wl,--wrap=malloc` routes every `malloc` of the library through the tester, which records the sizes and can make the n-th one fail.
- The sources `make` compiles are built again twice, in parallel: with AddressSanitizer (and the signed overflow check, where `cc` has it) for the functional tests, with `-g` alone for the leak tests under Valgrind. ASan, compiled in, is fast enough for every test and catches overflows even without a crash, on the stack too; Valgrind, 20 to 50 times slower, catches leaks and uninitialised values. The test binaries run in parallel too, norminette from the start. The clean rules are tried in a copy of the project, beside the other steps. A test file that does not link names the functions it misses, and the others still run.
- The test binaries print every test and tag the lines only `-v` shows: one run gives the terminal its view, and the trace of `--log` the full one.

## ✅ Self-test

The tester is tested too. It must pass a reference project without a warning, and catch known bugs, one patch each, with the lines it must report. All are solutions to the subject, so they stay in a private repository. `selftest/selftest.sh` runs the tester on all of them, as cloned in a project; GitHub Actions does it on every push and pull request, on Ubuntu 22.04 with `mawk` as on 42's machines and on the latest Ubuntu with `gawk`, and keeps the traces.

## 📋 Requirements

Linux with `bash` 4.4+, `cc` (AddressSanitizer used when available), `make`, `nm`, `valgrind`, `norminette` (`pipx install norminette`), `perl` and coreutils. A missing tool stops the run with the package that provides it; `valgrind` and `norminette` only skip their check.

## 📁 Structure

```
libft-fairy/
├── .github/workflows/   # the self-test, on every push
├── assets/banner.svg    # this page's banner
├── LICENSE              # MIT
├── run.sh               # the steps; its "fairy core" is shared by the four testers
├── utils.c              # malloc wrapper, allocation sizes, helpers; the C fairy core
├── libft_fairy.h        # EXPECT, EACH_MALLOC_FAILING, EACH_FAILING
├── basic_tests.c        # Part 1 and 2
├── basic_tests_lists.c  # Part 3
├── leak_tests.c         # Part 1 and 2 under Valgrind
├── leak_tests_lists.c   # Part 3 under Valgrind
└── selftest/            # runs the tester on a reference project and known bugs (private)
```

Adding a test: write a function of `EXPECT()` checks and add it to its group's table.

## 💖 Credits

Created with ✨ by **sys-harmony**. Issues and new edge cases are welcome. Released under the [MIT License](LICENSE).
