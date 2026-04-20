# Operating Systems Lab — Case Study on OS Concepts
## C Programming Project

**Institution:** NSS College of Engineering, Palakkad  
**Department:** Computer Science and Engineering  
**Course:** Operating Systems Lab  
**Group:** Group 6  
**Student:** MIDHUN.TC  
**Student ID:** NSS24CS102  
**Language:** C (C11 Standard)  
**Platform:** Linux (Ubuntu / Debian-based)  

---

## Table of Contents

1. [Repository Structure](#repository-structure)  
2. [Activity Descriptions](#activity-descriptions)  
3. [Dependencies](#dependencies)  
4. [Setup Instructions](#setup-instructions)  
5. [Compilation and Execution Commands](#compilation-and-execution-commands)  
6. [Sample Input and Output](#sample-input-and-output)  
7. [Code Quality Standards](#code-quality-standards)  
8. [OS Concepts Covered](#os-concepts-covered)  
9. [Author](#author)  

---

## 1. Repository Structure

```
os-lab-group6/
|
|-- scheduler.c             # Activity 1  - Hybrid Order Scheduler (Priority + FCFS)
|-- inventory_sync1.c       # Activity 2a - Thread Inventory (No Synchronization)
|-- inventory_sync2.c       # Activity 2b - Thread Inventory (Mutex Lock)
|-- inventory_sync3.c       # Activity 2c - Thread Inventory (Spinlock)
|-- bankers.c               # Activity 3  - Banker's Algorithm (Deadlock Avoidance)
|-- clock_cache.c           # Activity 4  - Clock Cache Replacement Algorithm
|-- README.md
```

---

## 2. Activity Descriptions

### Activity 1 — Hybrid Order Scheduler (`scheduler.c`)

Simulates an e-commerce order processing system with 30 randomly generated orders divided into Prime and Regular categories. Prime orders are processed first using FCFS (First Come First Serve) scheduling, followed by Regular orders. The program computes and reports average waiting times and total processing time for both categories.

**Key OS Concepts:** CPU Scheduling, FCFS, Priority Queues, Fairness Metrics.

---

### Activity 2 — Concurrent Inventory Management

Three progressive versions demonstrating the impact of synchronization on shared memory resources. Five threads each deduct 10 units from a shared inventory of 100. Only the synchronized versions consistently produce a correct final inventory of 50.

| File | Synchronization Method | Description |
|---|---|---|
| `inventory_sync1.c` | None | Demonstrates race condition — final inventory is unpredictable |
| `inventory_sync2.c` | Mutex Lock (`pthread_mutex_t`) | Thread-safe inventory update, guaranteed correct result |
| `inventory_sync3.c` | Spinlock (`pthread_spinlock_t`) | Thread-safe update using busy-wait synchronization |

**Key OS Concepts:** Multithreading, Race Conditions, Critical Sections, Mutex, Spinlock.

---

### Activity 3 — Banker's Algorithm (`bankers.c`)

Implements the Banker's Algorithm for deadlock avoidance with 4 processes (packers) and 4 resource types. The program computes the Need matrix (Max minus Allocation), evaluates available resources, and determines whether the system can reach a safe sequence without entering a deadlock state.

**Key OS Concepts:** Deadlock Avoidance, Resource Allocation, Safe State Detection.

---

### Activity 4 — Clock Cache Replacement Algorithm (`clock_cache.c`)

Simulates the Clock (Second-Chance) Page Replacement Algorithm with 8 cache frames and a reference string of 50 product view IDs. A circular pointer with reference bits determines which page to evict on a cache miss. The program displays the frame state after every miss and reports the total number of page faults.

**Key OS Concepts:** Page Replacement, Clock Algorithm, Cache Management, Reference Bits.

---

## 3. Dependencies

| Dependency | Purpose | Required By |
|---|---|---|
| `gcc` | C Compiler (C11 Standard) | All source files |
| `pthreads` (POSIX Threads) — `-lpthread` flag | Multithreading support | Activity 2 only (`inventory_sync1.c`, `inventory_sync2.c`, `inventory_sync3.c`) |
| `stdio.h`, `stdlib.h`, `time.h` | Standard C libraries | All source files |

### Installing GCC on Ubuntu / Debian

```bash
sudo apt update
sudo apt install gcc build-essential
```

---

## 4. Setup Instructions

**Step 1 — Clone the repository**

```bash
git clone https://github.com/<your-username>/os-lab-group6.git
cd os-lab-group6
```

**Step 2 — Verify GCC installation**

```bash
gcc --version
```

---

## 5. Compilation and Execution Commands

Note: Activities 1, 3, and 4 use standard `gcc` compilation. Activity 2 requires the additional `-lpthread` flag to link the POSIX threads library.

### Activity 1 — Hybrid Order Scheduler

```bash
gcc -o scheduler scheduler.c
./scheduler
```

### Activity 2a — No Synchronization (Race Condition Demonstration)

```bash
gcc -o inv_race inventory_sync1.c -lpthread
./inv_race
```

### Activity 2b — Mutex Lock

```bash
gcc -o inv_mutex inventory_sync2.c -lpthread
./inv_mutex
```

### Activity 2c — Spinlock

```bash
gcc -o inv_spin inventory_sync3.c -lpthread
./inv_spin
```

### Activity 3 — Banker's Algorithm

```bash
gcc -o bankers bankers.c
./bankers
```

### Activity 4 — Clock Cache Replacement

```bash
gcc -o clock_cache clock_cache.c
./clock_cache
```

---

## 6. Sample Input and Output

### Activity 1 — Hybrid Order Scheduler

```
===== HYBRID ORDER SCHEDULER (Simple Version) =====

Processing Orders:

Order  3 (Prime)   Waiting Time: 0
Order  7 (Prime)   Waiting Time: 3
Order 12 (Prime)   Waiting Time: 7
Order  1 (Regular) Waiting Time: 18
Order  5 (Regular) Waiting Time: 21

===== Results =====
Average Waiting Time (Prime):   3.33
Average Waiting Time (Regular): 19.50
Total Processing Time: 32
```

Note: Output varies each run due to random order generation via `srand(time(NULL))`.

---

### Activity 2a — No Synchronization (Race Condition)

```
Thread 140234 processing order...
Thread 140235 processing order...
Remaining inventory: 90
Remaining inventory: 90

Final inventory: 90
```

Note: Final inventory is incorrect (expected 50) due to unsynchronized concurrent access.

---

### Activity 2b — Mutex Lock

```
Thread 140234 updated inventory: 90
Thread 140235 updated inventory: 80
Thread 140236 updated inventory: 70
Thread 140237 updated inventory: 60
Thread 140238 updated inventory: 50

Final inventory: 50
```

---

### Activity 2c — Spinlock

```
Thread 140234 updated inventory: 90
Thread 140235 updated inventory: 80
Thread 140236 updated inventory: 70
Thread 140237 updated inventory: 60
Thread 140238 updated inventory: 50

Final inventory: 50
```

---

### Activity 3 — Banker's Algorithm

```
Need Matrix:
1 1 0 1
0 1 1 0
1 0 1 1
1 1 1 1

System is in SAFE STATE
Safe Sequence: P0 P1 P2 P3
```

---

### Activity 4 — Clock Cache Replacement Algorithm

**Input:** Enter 50 space-separated product IDs

```
1 2 3 4 5 6 7 8 1 2 3 9 10 1 2 4 5 6 7 8 3 9 10 1 2 ...
```

**Output:**

```
Enter 50 product views:
Product 1 loaded ->  1  -  -  -  -  -  -  -
Product 2 loaded ->  1  2  -  -  -  -  -  -
Product 3 loaded ->  1  2  3  -  -  -  -  -
Product 4 loaded ->  1  2  3  4  -  -  -  -
Product 5 loaded ->  1  2  3  4  5  -  -  -
...
Total Cache Miss (Page Faults) = 18
```

---

## 7. Code Quality Standards

| Standard | Implementation Details |
|---|---|
| Proper Indentation | Consistent 4-space indentation applied across all source files |
| Meaningful Variable Names | Descriptive identifiers used throughout, such as `processingTime`, `waitingTime`, `safeSeq`, `refbit`, `pCount`, and `rCount` |
| Comments for Complex Logic | Inline comments provided on critical sections, algorithm steps, synchronization blocks, and non-trivial loop constructs |
| Error Handling | Deadlock detection implemented in Banker's algorithm; negative wait-time clamped to zero in the scheduler; bounds checking applied in the cache module |

---

## 8. OS Concepts Covered

| Activity | Source File | OS Concept |
|---|---|---|
| Activity 1 | `scheduler.c` | CPU Scheduling — Priority with FCFS |
| Activity 2a | `inventory_sync1.c` | Race Condition — Unsynchronized Shared Memory |
| Activity 2b | `inventory_sync2.c` | Process Synchronization — Mutex Lock |
| Activity 2c | `inventory_sync3.c` | Process Synchronization — Spinlock |
| Activity 3 | `bankers.c` | Deadlock Avoidance — Banker's Algorithm |
| Activity 4 | `clock_cache.c` | Memory Management — Clock Page Replacement |

---

## 9. Author

**Name:** MIDHUN.TC  
**Role:** Tech Lead  
**Programme:** B.Tech Computer Science and Engineering  
**Institution:** NSS College of Engineering, Palakkad  
**Group:** Group 6  
**Student ID:** NSS24CS102  

---

*This project was developed as part of the Operating Systems Lab coursework at NSS College of Engineering, Palakkad.*
