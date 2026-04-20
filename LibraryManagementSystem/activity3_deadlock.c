#include <stdio.h>
#include <stdlib.h>

#define STUDENTS 5
#define BOOKS 5

// State tracking globally as proposed in the text
int allocation[STUDENTS][BOOKS]; // books currently held by each student
int request[STUDENTS][BOOKS];    // books each student is waiting for
int available[BOOKS];            // books temporarily not held
int finish[STUDENTS];            // detection finish tracking

const char* student_names[] = {"Alice", "Bob", "Carol", "Dave", "Eve"};
const char* book_titles[] = {"B1", "B2", "B3", "B4", "B5"};

/* Resource Preemption logic handling recovery */
void preempt(int victim) {
    printf("Preempting %s\n", student_names[victim]);
    for (int j = 0; j < BOOKS; j++) {
        if (allocation[victim][j]) {
            available[j] += allocation[victim][j];
            allocation[victim][j] = 0;
            printf("  -> Book %s returned to available pool.\n", book_titles[j]);
        }
        request[victim][j] = 0; // Clear the victim's request queue to resolve block
    }
}

/* Performs detection and optionally tracks the safe sequence */
int detect_deadlock(int print_seq) {
    int work[BOOKS];
    for (int i = 0; i < BOOKS; i++) {
        work[i] = available[i];
    }
    
    for (int i = 0; i < STUDENTS; i++) {
        finish[i] = 0;
    }
    
    int sequence[STUDENTS];
    int seq_idx = 0;

    int progress = 1;
    while (progress) {
        progress = 0;
        for (int i = 0; i < STUDENTS; i++) {
            if (finish[i] == 0) {
                // Check if all requested books can be satisfied by current work/available
                int can_allocate = 1;
                for (int j = 0; j < BOOKS; j++) {
                    if (request[i][j] > work[j]) {
                        can_allocate = 0;
                        break;
                    }
                }
                
                // Process successfully verified student
                if (can_allocate) {
                    for (int j = 0; j < BOOKS; j++) {
                        work[j] += allocation[i][j];
                    }
                    finish[i] = 1;      // Mark as complete
                    progress = 1;       // Register safe forward progress
                    sequence[seq_idx++] = i; 
                }
            }
        }
    }
    
    int deadlocked = 0;
    for (int i = 0; i < STUDENTS; i++) {
        if (finish[i] == 0) {
            deadlocked++;
        }
    }
    
    if (deadlocked > 0) {
        printf("Deadlock detected among %d students:\n", deadlocked);
        for (int i = 0; i < STUDENTS; i++) {
            if (finish[i] == 0) {
                printf(" - %s is deadlocked.\n", student_names[i]);
            }
        }
    } else {
        printf("No deadlock detected.\n");
        if (print_seq && seq_idx == STUDENTS) {
            printf("Execution sequence: ");
            for (int i = 0; i < seq_idx; i++) {
                printf("%s", student_names[sequence[i]]);
                if (i < seq_idx - 1) printf(" -> ");
            }
            printf("\n");
        }
    }
    
    return deadlocked;
}

int main() {
    printf("\n===== Book Borrowing Deadlock =====\n\n");

    // 1. Initial Setup — Creating the Circular Wait
    int holds[] = {0, 1, 2, 3, 4}; // student i holds book i
    int wants[] = {1, 2, 3, 4, 0}; // student i wants book (i+1)%5
    
    for (int i = 0; i < BOOKS; i++) {
        available[i] = 1; // Initially 1 copy per book exists
    }

    // Zero-out allocation and request structures
    for (int i = 0; i < STUDENTS; i++) {
        for (int j = 0; j < BOOKS; j++) {
            allocation[i][j] = 0;
            request[i][j] = 0;
        }
    }

    printf("[1] Initial State (Creating Circular Wait)\n");
    for (int i = 0; i < STUDENTS; i++) {
        // Enact holding and requesting cycle
        allocation[i][holds[i]] = 1;
        available[holds[i]] -= 1;
        request[i][wants[i]] = 1;
        printf("  - %s holds %s and waits for %s\n", student_names[i], book_titles[holds[i]], book_titles[wants[i]]);
    }
    
    // Display System Information
    printf("  Initial Available Pool: ");
    for(int i = 0; i < BOOKS; i++) printf("%s:%d ", book_titles[i], available[i]);
    printf("\n");

    // 2. Deadlock Detection Check
    printf("\n[2] Running Deadlock Detection Circuit...\n");
    int deadlocked_count = detect_deadlock(0);

    // 3. Initiate Preemption to resolve Deadly Embrace
    if (deadlocked_count > 0) {
        printf("\n[3] Resolving Deadlock via Resource Preemption...\n");
        // Always select the first deadlocked student array-wise (Alice)
        for (int i = 0; i < STUDENTS; i++) {
            if (finish[i] == 0) {
                preempt(i);
                break;
            }
        }
    }
    
    printf("  Current Available Pool: ");
    for(int i = 0; i < BOOKS; i++) printf("%s:%d ", book_titles[i], available[i]);
    printf("\n");

    // 4. Re-run detection algorithm tracking the simulated execution order
    printf("\n[4] Execution Order and resolution...\n");
    detect_deadlock(1); // Call again with tracing logic printing enabled
    
    printf("\n[5] Final state — All books returned efficiently, all students completed.\n\n");
    
    return 0;
}
