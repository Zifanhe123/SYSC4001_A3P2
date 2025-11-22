// common.h - Part 2.b (with semaphores)

#ifndef COMMON_H
#define COMMON_H

#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <errno.h>
#include <semaphore.h>

#define NUM_QUESTIONS 5
#define MAX_LINE_LEN  64
#define MAX_EXAMS     32

// Shared data structure in shared memory
typedef struct {
    char rubric[NUM_QUESTIONS][MAX_LINE_LEN];
    int  num_exams;
    char exam_files[MAX_EXAMS][64];
    int  current_exam_index;

    int  student_number;
    int  question_done[NUM_QUESTIONS];

    int  finished;          // 1 when student 9999 reached

    // Semaphores for Part 2.b
    sem_t rubric_mutex;     // protects rubric + rubric file
    sem_t exam_mutex;       // protects current exam + question_done[]
} shared_data_t;

// shared.c functions
void die(const char *msg);
void load_rubric(shared_data_t *sh);
void save_rubric(shared_data_t *sh);
void load_exam_list(shared_data_t *sh);
void load_exam(shared_data_t *sh, int idx);
void init_semaphores(shared_data_t *sh);
void destroy_semaphores(shared_data_t *sh);

// ta.c function
void ta_process(shared_data_t *sh, int ta_id);

#endif // COMMON_H
