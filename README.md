# SYSC4001 Assignment 3 – Part 2  
### Concurrent TAs with Shared Memory and Semaphores  
**Student Number: 101258593**

This repository contains two implementations of the “TA exam marking” concurrency problem for  
**SYSC 4001 – Assignment 3, Part 2**.  

- **Part2a_no_semaphores_101258593**  
  Uses shared memory and multiple TA processes, but **no synchronization**, so race conditions occur.

- **Part2b_with_semaphores_101258593**  
  Extends Part 2.a by adding **POSIX unnamed semaphores** to ensure mutual exclusion and proper coordination.


---

## Project Structure

```text
SYSC4001_A3P2/
│
├── Part2a_no_semaphores/
│   ├── common.h
│   ├── shared.h
│   ├── shared.c
│   ├── ta.c
│   ├── main.c
│   ├── Makefile
│   ├── rubric.txt
│   ├── exam_list.txt
│   └── exams/
│       ├── exam1.txt
│       ├── ...
│       └── exam20.txt
│
└── Part2b_with_semaphores/
    ├── common.h
    ├── shared.h
    ├── shared.c
    ├── ta.c
    ├── main.c
    ├── Makefile
    ├── rubric.txt
    ├── exam_list.txt
    └── exams/
        ├── exam1.txt
        ├── ...
        └── exam20.txt

