// common.h - Part 2.a (no semaphores)

#ifndef COMMON_H
#define COMMON_H

#define _XOPEN_SOURCE 700

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>
#include <errno.h>

#define NUM_QUESTIONS 5
#define MAX_LINE_LEN  64
#define MAX_EXAMS     32

typedef struct {
    char rubric[NUM_QUESTIONS][MAX_LINE_LEN];   // rubric lines
    int  num_exams;
    char exam_files[MAX_EXAMS][64];
    int  current_exam_index;

    int  student_number;                        // current exam's student number
    int  question_done[NUM_QUESTIONS];          // 0 = not done, 1 = done

    int  finished;                              // 1 when student 9999 reached
} shared_data_t;

// shared.c
void die(const char *msg);
void load_rubric(shared_data_t *sh);
void save_rubric(shared_data_t *sh);
void load_exam_list(shared_data_t *sh);
void load_exam(shared_data_t *sh, int idx);

// ta.c
void ta_process(shared_data_t *sh, int ta_id);

#endif // COMMON_H
