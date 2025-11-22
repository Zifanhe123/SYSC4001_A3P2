// shared.c - Part 2.a helper functions

#include "shared.h"

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Read rubric.txt into shared memory
void load_rubric(shared_data_t *sh) {
    FILE *f = fopen("rubric.txt", "r");
    if (!f) die("fopen rubric.txt");

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        if (!fgets(sh->rubric[i], MAX_LINE_LEN, f)) {
            fprintf(stderr, "rubric.txt has fewer than %d lines\n", NUM_QUESTIONS);
            fclose(f);
            exit(EXIT_FAILURE);
        }
        sh->rubric[i][strcspn(sh->rubric[i], "\r\n")] = '\0';
    }

    fclose(f);
}

// Save rubric back to rubric.txt (no synchronization in Part 2.a)
void save_rubric(shared_data_t *sh) {
    FILE *f = fopen("rubric.txt", "w");
    if (!f) {
        perror("fopen rubric.txt for writing");
        return;
    }
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        fprintf(f, "%s\n", sh->rubric[i]);
    }
    fclose(f);
}

// Load list of exam files from exam_list.txt
void load_exam_list(shared_data_t *sh) {
    FILE *f = fopen("exam_list.txt", "r");
    if (!f) die("fopen exam_list.txt");

    sh->num_exams = 0;
    while (sh->num_exams < MAX_EXAMS &&
           fgets(sh->exam_files[sh->num_exams], 64, f)) {

        sh->exam_files[sh->num_exams][strcspn(sh->exam_files[sh->num_exams], "\r\n")] = '\0';

        if (sh->exam_files[sh->num_exams][0] != '\0') {
            sh->num_exams++;
        }
    }
    fclose(f);

    if (sh->num_exams == 0) {
        fprintf(stderr, "No exams in exam_list.txt\n");
        exit(EXIT_FAILURE);
    }
}

// Load exam file at given index into shared memory
void load_exam(shared_data_t *sh, int idx) {
    if (idx < 0 || idx >= sh->num_exams) {
        fprintf(stderr, "Exam index %d out of range\n", idx);
        sh->finished = 1;
        return;
    }

    const char *fname = sh->exam_files[idx];
    FILE *f = fopen(fname, "r");
    if (!f) die("fopen exam file");

    int sn = 0;
    if (fscanf(f, "%d", &sn) != 1) {
        fprintf(stderr, "Could not read student number from %s\n", fname);
        fclose(f);
        exit(EXIT_FAILURE);
    }
    fclose(f);

    sh->student_number = sn;
    sh->current_exam_index = idx;
    for (int i = 0; i < NUM_QUESTIONS; i++) {
        sh->question_done[i] = 0;
    }

    printf("[PARENT] Loaded exam %s (student %04d)\n", fname, sn);
    fflush(stdout);

    if (sn == 9999) {
        sh->finished = 1;
    } else {
        sh->finished = 0;
    }
}
