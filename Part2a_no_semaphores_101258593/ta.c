// ta.c - TA behavior for Part 2.a (no semaphores)

#include "common.h"

void ta_process(shared_data_t *sh, int ta_id) {
    srand(time(NULL) ^ getpid());

    while (1) {
        if (sh->finished) {
            printf("[TA %d] Detected finished flag, exiting.\n", ta_id);
            fflush(stdout);
            break;
        }

        int current_student = sh->student_number;
        printf("[TA %d] Reviewing rubric for student %04d\n",
               ta_id, current_student);
        fflush(stdout);

        // 1) Review (and maybe modify) rubric
        for (int q = 0; q < NUM_QUESTIONS; q++) {
            // Delay 0.5–1.0 s
            int delay_ms = 500 + rand() % 501;
            usleep(delay_ms * 1000);

            // 50% chance to "fix" rubric
            int need_fix = rand() % 2;
            if (need_fix) {
                char *line = sh->rubric[q];
                char *comma = strchr(line, ',');
                if (comma && comma[1] != '\0') {
                    char old = comma[1];
                    comma[1] = (char)(comma[1] + 1);

                    printf("[TA %d] Corrected rubric Q%d: %c -> %c\n",
                           ta_id, q + 1, old, comma[1]);
                    fflush(stdout);

                    // Save rubric back (race allowed in Part 2.a)
                    save_rubric(sh);
                }
            }
        }

        // 2) Mark questions
        while (1) {
            if (sh->finished) break;

            int chosen_q = -1;
            for (int q = 0; q < NUM_QUESTIONS; q++) {
                if (sh->question_done[q] == 0) {
                    chosen_q = q;
                    sh->question_done[q] = 1;   // race allowed
                    break;
                }
            }

            if (chosen_q == -1) {
                // No more questions on this exam
                break;
            }

            // Marking delay: 1.0–2.0 s
            int delay_ms = 1000 + rand() % 1001;
            usleep(delay_ms * 1000);

            printf("[TA %d] Marked student %04d question %d\n",
                   ta_id, current_student, chosen_q + 1);
            fflush(stdout);
        }

        // 3) If all questions done, try to load next exam
        int all_done = 1;
        for (int q = 0; q < NUM_QUESTIONS; q++) {
            if (sh->question_done[q] == 0) {
                all_done = 0;
                break;
            }
        }

        if (all_done) {
            int next = sh->current_exam_index + 1;
            if (next >= sh->num_exams) {
                printf("[TA %d] No more exams. Setting finished.\n", ta_id);
                sh->finished = 1;
                fflush(stdout);
                break;
            }

            printf("[TA %d] Loading next exam (index %d)\n", ta_id, next);
            fflush(stdout);

            load_exam(sh, next);

            if (sh->student_number == 9999) {
                printf("[TA %d] Loaded student 9999. Setting finished.\n", ta_id);
                fflush(stdout);
                sh->finished = 1;
                break;
            }
        }

        // Then loop again with new exam
    }

    printf("[TA %d] Exiting.\n", ta_id);
    fflush(stdout);
}
