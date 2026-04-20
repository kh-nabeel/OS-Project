# Digital Library Resource Manager

This repository contains the source code for the "Digital Library Resource Manager" Operating Systems project. The project is split into four distinct activities designed to map classic Operating System conceptual problems to real-world library administration challenges. 

## Overview

1. **Activity 1: Book Issue Scheduling (CO1)**  
   - Employs a Completely Fair Scheduler (CFS) virtualization strategy to equitably distribute processing time among 20 varying book requests (Issue, Return, Renewal).

2. **Activity 2: Reading Room Seat Allocation (CO2)**  
   - Utilizes counting semaphores and mutex locks via POSIX threads (`pthreads`) to manage synchronous access for 20 students competing for 15 reading room seats, simulating wait lengths and seat timeouts.

3. **Activity 3: Book Borrowing Deadlock (CO3)**  
   - Implements a resource allocation diagram loop simulating a circular deadly embrace between 5 students and 5 books. It uses Deadlock Detection algorithms and Resource Preemption to recover from and resolve the block seamlessly. 

4. **Activity 4: Book Catalog Memory Management (CO4)**  
   - Generates a Two-level structured Page Table. It decomposes 16-bit virtual memory addresses, allocating sub-pages dynamically to measure up to 81.2% memory structure savings mapped over arrays modeling catalog hits and page faults. 

---

## Technical Dependencies & Setup Requirements

The software implementations primarily leverage standard C system libraries along with POSIX compliant routines (`<pthread.h>`, `<unistd.h>`, `<semaphore.h>`).

* **Operating System**: Linux Environment (Ubuntu, Debian, macOS, or Windows Subsystem for Linux - WSL). 
* **Compiler**: GCC (GNU Compiler Collection).
* **Build tool (Optional)**: `make` or terminal access to run GCC manually.

> **Note to Windows Evaluators:** Activity 2 extensively implements kernel-dependent POSIX threading `pthread` which does not compile on native Windows C out-of-the-box (like MSVC). Please ensure you compile and run these sources using WSL, MSYS2, or MinGW on Windows machinery, or simply use an online Linux terminal environment.

---

## Compilation / Execution Commands

To execute each respective environment, navigate your terminal into the root directory of this repository and compile each script leveraging standard `gcc` tools.

#### 1. Book Issue Scheduling
Compile:
```bash
gcc activity1_cfs.c -o activity1
```
Run:
```bash
./activity1
```

#### 2. Reading Room Seat Allocation
Compile (requires pthread linking):
```bash
gcc activity2_seats.c -o activity2 -lpthread
```
Run:
```bash
./activity2
```

#### 3. Book Borrowing Deadlock
Compile:
```bash
gcc activity3_deadlock.c -o activity3
```
Run:
```bash
./activity3
```

#### 4. Book Catalog Memory Management
Compile:
```bash
gcc activity4_memory.c -o activity4
```
Run:
```bash
./activity4
```

---

## Sample Execution Output Overviews

#### Activity 2 (Seat Allocation Partial Output)
```text
===== Reading Room Seat Allocation =====
Total Seats : 15
Students    : 20 (staggered 1-second arrival)
----------------------------------------

Student 1 arrives
Student 1 got a seat
Student 2 arrives
Student 2 got a seat
...
Student 1 leaves seat
Student 17 arrives
Student 17 got a seat
```

#### Activity 3 (Deadlock Resolution Output Segment)
```text
[2] Running Deadlock Detection Circuit...
Deadlock detected among 5 students:
 - Alice is deadlocked.
 - Bob is deadlocked.
 - Carol is deadlocked.
 - Dave is deadlocked.
 - Eve is deadlocked.

[3] Resolving Deadlock via Resource Preemption...
Preempting Alice
  -> Book B1 returned to available pool.
  Current Available Pool: B1:1 B2:0 B3:0 B4:0 B5:0 

[4] Execution Order and resolution...
No deadlock detected.
Execution sequence: Alice -> Eve -> Dave -> Carol -> Bob

[5] Final state — All books returned efficiently, all students completed.
```

#### Activity 4 (Memory Management Summary Output)
```text
--- Results ---
Total accesses         : 35
Page faults            : 30
Page hits              : 5
Hit rate               : 14.3%
Frames used            : 30 / 64
Inner tables allocated : 2

--- Memory Savings Analysis ---
Single-level table size   : 2048 bytes
Two-level table size      : 384 bytes (128 outer + 256 inner)
Memory saved              : 1664 bytes (81.2%)
```
