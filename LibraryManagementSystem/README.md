# Library Management System

This repository contains the source code for the "**Library Management System**" Operating Systems project. The project demonstrates the application of core Operating System concepts to real-world library administration challenges. It features four distinct activities addressing CPU scheduling, process synchronization, deadlock detection and recovery, and memory management.

## Project Overview & Activities

The system uses foundational OS mechanics to orchestrate library resources efficiently and without conflicts.

### 1. Activity 1: Book Issue Scheduling (CO1)
*   **OS Concept**: CPU Scheduling (Completely Fair Scheduler - CFS)
*   **Scenario**: 20 students submit varying requests: issuing a new book, returning an existing one, or renewing a loan. Each task has a different complexity weight (Issue: 3, Return: 1, Renewal: 2).
*   **Algorithm Design**: Employs the CFS logic using a "virtual runtime". Students with the minimum accumulated runtime receive librarian attention next. This prevents complex issues from starving simpler requests (like returns), ensuring strict fairness across all user requests.

### 2. Activity 2: Reading Room Seat Allocation (CO2)
*   **OS Concept**: Process Synchronization (Semaphores and Mutex Locks)
*   **Scenario**: 20 students arrive at a library reading room with a strict capacity of 15 seats. Arrivals are staggered by 1 second intervals.
*   **Algorithm Design**: Modeling each student as a POSIX thread, the program uses a counting semaphore initialized to the seat limit (15). A `pthread` mutex lock acts as a gatekeeper for a shared waiting queue counter. It prevents race conditions when students enter, queue due to capacity, or leave when their reading session completes.

### 3. Activity 3: Book Borrowing Deadlock (CO3)
*   **OS Concept**: Deadlock Detection and Recovery (Resource Preemption)
*   **Scenario**: 5 students each hold exactly 1 book and are waiting for a second book held by another student, creating an unbreakable circular dependency—a classical "Deadly Embrace".
*   **Algorithm Design**: Implements a deadlock detection algorithm simulating the resource-allocation work graph. When a circular wait is observed, the system forcibly preempts its first victim (Alice), returning her book to the pool to resolve the lock and allowing the entire sequence to successfully complete.

### 4. Activity 4: Book Catalog Memory Management (CO4)
*   **OS Concept**: Hierarchical Virtual Memory (Two-Level Paging)
*   **Scenario**: Translating virtual locations of 30 library book catalog records into physical RAM frame pointers.
*   **Algorithm Design**: Utilizes a 16-bit virtual address divided into Outer Table, Inner Table, and Offset slices. Rather than reserving all addressable space, inner tables are mapped on-demand (`calloc`) during page faults, calculating up to an 81.2% memory structure usage savings compared to single-level mappings.

---

## Technical Dependencies & Setup Requirements

The core source files employ standard C system libraries along with POSIX compliant routines (`<pthread.h>`, `<unistd.h>`, `<semaphore.h>`).

*   **Operating System**: Linux Environment (Ubuntu, Debian, macOS, or Windows Subsystem for Linux - WSL).
*   **Compiler**: GCC (GNU Compiler Collection).
*   **Build tool (Optional)**: Terminal access to run GCC manually.

> **Note**: Activity 2 relies upon kernel-dependent POSIX threading which does not natively compile on out-of-the-box Windows MSVC compilers. Use WSL or an online Linux terminal environment.

---

## Compilation / Execution Commands

To execute each respective environment, navigate your terminal into the root directory of this repository and compile each script leveraging standard `gcc` tools.

#### 1. Book Issue Scheduling
Compile: `gcc activity1_cfs.c -o activity1`  
Run: `./activity1`

#### 2. Reading Room Seat Allocation
Compile: `gcc activity2_seats.c -o activity2 -lpthread`  
Run: `./activity2`

#### 3. Book Borrowing Deadlock
Compile: `gcc activity3_deadlock.c -o activity3`  
Run: `./activity3`

#### 4. Book Catalog Memory Management
Compile: `gcc activity4_memory.c -o activity4`  
Run: `./activity4`

---

## Complete Execution Outputs

### Activity 1: Book Issue Scheduling Output
```text
===== Library CFS Scheduling =====
ID    | Name       | Type     | Weight | Initial VRT
------------------------------------------------------
ID:1   Alice      Issue      Weight:3  Initial VRT:4
ID:2   Bob        Issue      Weight:3  Initial VRT:1
... (20 students initialized with random VRT) ...

--- CFS Scheduling Start ---

Round 1 (Sorting by lowest vruntime)
Processing: Grace      [Issue  ] | Burst: 3 | VRT:  0 ->  3

Round 2 (Sorting by lowest vruntime)
Processing: Quinn      [Renewal] | Burst: 2 | VRT:  0 ->  2

... (Iterative rounds adjusting min vruntime until completion) ...

Round 20 (Sorting by lowest vruntime)
Processing: Ivy        [Renewal] | Burst: 2 | VRT:  9 -> 11

--- All Requests Completed ---
```

### Activity 2: Reading Room Seat Allocation Output
```text
===== Reading Room Seat Allocation =====
Total Seats : 15
Students    : 20 (staggered 1-second arrival)
----------------------------------------

Student 1 arrives
Student 1 got a seat
Student 2 arrives
Student 2 got a seat
Student 1 leaves seat
Student 3 arrives
Student 3 got a seat
Student 2 leaves seat
... (1-second stagger prevents full capacity limits triggering) ...
Student 19 arrives
Student 19 got a seat
Student 18 leaves seat
Student 20 arrives
Student 20 got a seat
Student 19 leaves seat
Student 20 leaves seat

--- Reading Room Simulation Complete ---
```

### Activity 3: Book Borrowing Deadlock Output
```text
===== Book Borrowing Deadlock =====

[1] Initial State (Creating Circular Wait)
  - Alice holds B1 and waits for B2
  - Bob holds B2 and waits for B3
  - Carol holds B3 and waits for B4
  - Dave holds B4 and waits for B5
  - Eve holds B5 and waits for B1
  Initial Available Pool: B1:0 B2:0 B3:0 B4:0 B5:0 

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

### Activity 4: Book Catalog Memory Management Output
```text
===== Book Catalog Memory Management (Two-level Paging) =====

Access Record 00 (VA: 0000) -> FAULT (PA: 0000)
Access Record 01 (VA: 0100) -> FAULT (PA: 0100)
... (Up to Record 29) ...
Access Record 29 (VA: 1D00) -> FAULT (PA: 1D00)

--- Re-accessing records 0 to 4 to establish hits ---
Access Record 00 (VA: 0000) -> HIT   (PA: 0000)
Access Record 01 (VA: 0100) -> HIT   (PA: 0100)
Access Record 02 (VA: 0200) -> HIT   (PA: 0200)
Access Record 03 (VA: 0300) -> HIT   (PA: 0300)
Access Record 04 (VA: 0400) -> HIT   (PA: 0400)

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
