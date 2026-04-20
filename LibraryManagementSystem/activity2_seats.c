#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define TOTAL_SEATS 15
#define STUDENTS 20

// Synchronization constructs
sem_t seats;               // Counting semaphore initialized to TOTAL_SEATS
pthread_mutex_t mutex;     // Mutex lock to protect shared wait queue counter
int waiting_students = 0;  // Shared tracking counter

/* Thread logic representing an arriving student */
void* student(void* arg) {
    int id = *((int*)arg);
    printf("Student %d arrives\n", id);

    // Attempt to grab a seat instantly using non-blocking trywait
    if (sem_trywait(&seats) == 0) {
        printf("Student %d got a seat\n", id);
        
        sleep(2); // simulate reading in the reading room
        
        printf("Student %d leaves seat\n", id);
        sem_post(&seats); // release the seat
    } else {
        // Seat not available, student enters waiting queue
        pthread_mutex_lock(&mutex);
        waiting_students++;
        printf("Student %d waiting... (Queue: %d)\n", id, waiting_students);
        pthread_mutex_unlock(&mutex);

        sleep(3); // simulate waiting patiently before another retry

        // Retry after waiting timeout
        if (sem_trywait(&seats) == 0) {
            pthread_mutex_lock(&mutex);
            waiting_students--;
            pthread_mutex_unlock(&mutex);

            printf("Student %d got a seat after waiting\n", id);
            sleep(2); // simulate reading
            sem_post(&seats);
        } else {
            // Still no seat, student gives up and leaves
            pthread_mutex_lock(&mutex);
            waiting_students--;
            pthread_mutex_unlock(&mutex);
            printf("Student %d left due to timeout\n", id);
        }
    }
    return NULL; // Ensure thread exit signature returns a pointer
}

int main() {
    pthread_t threads[STUDENTS];
    int ids[STUDENTS];
    
    // Initialize counting semaphore for TOTAL_SEATS
    sem_init(&seats, 0, TOTAL_SEATS);
    // Initialize mutex for protecting the waiting queue counter
    pthread_mutex_init(&mutex, NULL);
    
    printf("\n===== Reading Room Seat Allocation =====\n");
    printf("Total Seats : %d\n", TOTAL_SEATS);
    printf("Students    : %d (staggered 1-second arrival)\n", STUDENTS);
    printf("----------------------------------------\n\n");

    /* Spawn 20 student threads simulating peak library crowd */
    for (int i = 0; i < STUDENTS; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, student, &ids[i]);
        
        // Simulating the 1-second staggered arrival explicitly shown in the project
        sleep(1); 
    }

    // Wait for all threads to complete their execution securely
    for (int i = 0; i < STUDENTS; i++) {
        pthread_join(threads[i], NULL);
    }
    
    // Clean up synchronization constructs
    sem_destroy(&seats);
    pthread_mutex_destroy(&mutex);
    
    printf("\n--- Reading Room Simulation Complete ---\n");
    return 0;
}
