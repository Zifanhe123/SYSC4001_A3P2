#include "common.h"
#include <unistd.h>


void ta_process(shared_data_t *sh, int ta_id) {

    srand(time(NULL) ^ getpid());

    while (1) {

        if (sh->finished) {
            printf("[TA %d] Finished detected.\n", ta_id);
            return;
        }

        int current_student;

        sem_wait(&sh->exam_mutex);
        current_student = sh->student_number;
        sem_post(&sh->exam_mutex);

        // RUBRIC REVIEW
        for (int q = 0; q < NUM_QUESTIONS; q++) {

            usleep((500 + rand()%501) * 1000);

            if (rand() % 2) {

                sem_wait(&sh->rubric_mutex);

                char *comma = strchr(sh->rubric[q], ',');
                if (comma && comma[1] != '\0') {
                    comma[1]++;
                    save_rubric(sh);
                    printf("[TA %d] Updated rubric Q%d\n", ta_id, q+1);
                }

                sem_post(&sh->rubric_mutex);
            }
        }

        // MARK QUESTIONS
        while (1) {

            int q = -1;

            sem_wait(&sh->exam_mutex);

            if (sh->finished) {
                sem_post(&sh->exam_mutex);
                return;
            }

            for (int i = 0; i < NUM_QUESTIONS; i++) {
                if (!sh->question_done[i]) {
                    q = i;
                    sh->question_done[i] = 1;
                    break;
                }
            }

            sem_post(&sh->exam_mutex);

            if (q == -1) break;

            usleep((1000 + rand()%1001) * 1000);

            printf("[TA %d] Marked student %04d Q%d\n",
                   ta_id, current_student, q+1);
        }

        // LOAD NEXT EXAM
        sem_wait(&sh->exam_mutex);

        int all_done = 1;
        for (int i = 0; i < NUM_QUESTIONS; i++)
            if (!sh->question_done[i])
                all_done = 0;

        if (all_done) {

            int next = sh->current_exam_index + 1;
            load_exam(sh, next);

            if (sh->finished) {
                sem_post(&sh->exam_mutex);
                return;
            }
        }

        sem_post(&sh->exam_mutex);
    }
}
