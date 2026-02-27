# Concurrent Seat Allocation System (C++)

## Overview

This project implements a multithreaded seat allocation system in C++ to demonstrate safe concurrency, shared state protection, and thread coordination.

The program simulates multiple customers attempting to book seats concurrently. A shared seat container is protected using mutex-based synchronization to prevent race conditions and ensure data consistency.

The goal of this implementation is to model a simplified real-world booking workflow while applying modern C++ concurrency primitives correctly and efficiently.

---

## Problem Statement

When multiple threads attempt to modify shared data simultaneously, race conditions can occur.  
In a booking system, this could lead to:

- Double allocation of the same seat  
- Inconsistent seat states  
- Corrupted shared data  

This project addresses that problem by isolating critical sections and enforcing mutual exclusion.

---

## Architecture

### Shared Resources

- `std::vector<bool> seats`  
  Represents seat availability (false = available, true = booked)

- `std::mutex seatMutex`  
  Protects seat state during modification

- `std::mutex coutMutex`  
  Ensures clean, non-interleaved console output

### Concurrency Model

- Each customer runs in its own `std::thread`
- Threads compete for seat allocation
- Critical section is limited strictly to seat state modification
- Output handling is separated from booking logic to reduce lock contention

---

## Implementation Strategy

1. Threads are created dynamically and stored in a `std::vector<std::thread>`.
2. Each thread attempts to locate the first available seat.
3. Seat scanning and modification occur inside a protected critical section.
4. Logging is handled in a separate mutex-protected block.
5. Threads are joined before program termination to ensure proper synchronization.

---

## Key Concepts Demonstrated

- Multithreading using `std::thread`
- Mutual exclusion via `std::mutex`
- RAII locking with `std::lock_guard`
- Scoped lock lifetime management
- Safe iteration and modification of shared containers
- Separation of concerns between logic and logging
- Thread coordination using `join()`

---

## Build Instructions

### Requirements

- C++17 or newer
- g++ or clang++ with pthread support

### Compile

```bash
g++ -std=c++17 -pthread src/main.cpp -o app