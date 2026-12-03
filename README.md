# Advanced C++

Practice programs for intermediate-to-advanced C++ and the systems topics around it: standard containers rebuilt from scratch, smart pointers, templates, concurrency, Linux I/O system calls, design principles and low-latency performance.

Each folder covers one topic and holds small, standalone programs. Most are a single `.cpp` file with its own `main()`.

## Contents

| Folder | Topic | Notes |
|---|---|---|
| [`Basics/`](Basics) | Core language revision | `back_to_basics.cpp`, `basics2.cpp` |
| [`lambdas/`](lambdas) | Lambda expressions | Captures, lambdas used as comparators |
| [`Templates/`](Templates) | Templates and type deduction | Function templates, `T&&` forwarding references, template type deduction rules |
| [`Smart_Pointers/`](Smart_Pointers) | Smart pointers | Hand-written `VS::unique_ptr` in `unique_ptr.cpp`, used by `main.cpp` |
| [`StringClass/`](StringClass) | A custom `String` class | Manages its own memory (rule of 3/5) in `String.h` / `String.cpp` |
| [`Vector/`](Vector) | A custom `vector` | `MyVector` is just started |
| [`deque/`](deque) | A custom `std::deque` | Stores elements in fixed-size blocks, tracked by a map of block pointers. Tests are in `test_deque.h`; design notes are in `Notes.txt` |
| [`multiThreading/`](multiThreading) | Concurrency with `std::thread` | Joining vs. detaching threads, `mutex`, `recursive_mutex`, `timed_mutex`, `try_lock`, `std::try_lock`, `lock_guard`, variadic functions |
| [`system_calls/`](system_calls) | Linux I/O multiplexing | A client and server built with [`select`](system_calls/select/README.md) and with [`epoll`](system_calls/epoll/README.md) |
| [`Design_Patterns/`](Design_Patterns) | Design principles | SOLID, starting with the open/closed principle |
| [`learnBoost/`](learnBoost) | Boost libraries | Arbitrary-precision integers (`BigIntegers.cpp`) |
| [`MakeFile/`](MakeFile) | Writing Makefiles | Compiling more than one file with `make` |
| [`cache/`](cache) | CPU cache performance | Work in progress: a microbenchmark for how long a cold L1 cache read takes |
| [`misc/`](misc) | Scratch experiments | |

## Requirements

- Linux. `system_calls/` uses `<sys/epoll.h>` and POSIX sockets.
- A C++20 compiler (GCC 11 or newer, or Clang 14 or newer). Some files include `<bits/stdc++.h>`, which only GCC provides.
- CMake 3.10 or newer, for `multiThreading/` and `system_calls/`.
- Boost headers, for `learnBoost/`, `Design_Patterns/main.cpp` and `misc/`. On Ubuntu: `sudo apt install libboost-dev`.

## Building and running

### Single-file programs

```bash
g++ -std=c++20 -Wall -Wextra lambdas/main.cpp -o /tmp/lambdas && /tmp/lambdas
```

### Programs with more than one file

```bash
# String class
cd StringClass && g++ -std=c++20 main1.cpp String.cpp -o main1 && ./main1

# deque (main.cpp includes the header and the tests)
cd deque && g++ -std=c++20 main.cpp && ./a.out

# Makefile practice
cd MakeFile && make && ./output
```

### CMake projects

`multiThreading/` builds an executable for every `.cpp` file in the folder:

```bash
cd multiThreading
cmake -S . -B build && cmake --build build
./build/mutex
```

`system_calls/select` and `system_calls/epoll` each build a server, a client and a launcher that starts several clients:

```bash
cd system_calls/epoll
cmake -S . -B build && cmake --build build
cd build
./server &        # terminal 1, or run it in the background
./main            # starts several clients against 127.0.0.1:8080
```

You can also use the custom targets: `cmake --build build --target run_server` and `--target run_clients`.

## Conventions

- Build output (`a.out`, `*.o`, `build/`, `perf.data`) is ignored by git. See `.gitignore`.
- Build CMake projects out of source, in a `build/` directory.
