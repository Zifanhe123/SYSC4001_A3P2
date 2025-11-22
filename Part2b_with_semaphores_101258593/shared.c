#include "shared.h"

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void load_rubric(shared_data_t *sh) {

    FILE *f = fopen("rubric.txt", "r");
    if (!f) die("rubric.txt open failed");

    for (int i = 0; i < NUM_QUESTIONS; i++) {
        fgets(sh->rubric[i], MAX_LINE_LEN, f);
        sh->rubric[i][strcspn(sh->rubric[i], "\r\n")] = '\0';
    }

    fclose(f);
}

void save_rubric(shared_data_t *sh) {

    FILE *f = fopen("rubric.txt", "w");
    if (!f) die("rubric.txt write failed");

    for (int i = 0; i < NUM_QUESTIONS; i++)
        fprintf(f, "%s\n", sh->rubric[i]);

    fclose(f);
}

void load_exam_list(shared_data_t *sh) {

    FILE *f = fopen("exam_list.txt", "r");
    if (!f) die("exam_list.txt open failed");

    sh->num_exams = 0;
    while (sh->num_exams < MAX_EXAMS &&
           fgets(sh->exam_files[sh->num_exams], 64, f)) {

        sh->exam_files[sh->num_exams]
            [strcspn(sh->exam_files[sh->num_exams], "\r\n")] = '\0';

        if (sh->exam_files[sh->num_exams][0] != '\0')
            sh->num_exams++;
    }

    fclose(f);
}

void load_exam(shared_data_t *sh, int idx) {

    if (idx >= sh->num_exams) {
        sh->finished = 1;
        return;
    }

    FILE *f = fopen(sh->exam_files[idx], "r");
    if (!f) die("exam file open failed");

    fscanf(f, "%d", &sh->student_number);
    fclose(f);

    sh->current_exam_index = idx;

    for (int i = 0; i < NUM_QUESTIONS; i++)
        sh->question_done[i] = 0;

    if (sh->student_number == 9999)
        sh->finished = 1;
}

void init_semaphores(shared_data_t *sh) {

    sem_init(&sh->rubric_mutex, 1, 1);
    sem_init(&sh->exam_mutex,   1, 1);
}

void destroy_semaphores(shared_data_t *sh) {

    sem_destroy(&sh->rubric_mutex);
    sem_destroy(&sh->exam_mutex);
}
