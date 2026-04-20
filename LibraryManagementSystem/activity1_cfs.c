#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STUDENTS 20
#define TIMESLICE 3

/* Structure to hold student request information */
typedef struct {
    int id;
    char name[30];
    char typeName[10];
    int weight;       // Processing weight / burst time
    int vruntime;     // Virtual runtime used by CFS
    int executed;     // Status flag to track if already processed
} Student;

/* Comparison function for qsort to sort students by their virtual runtime */
int cmp(const void *a, const void *b) {
    const Student *s1 = (const Student *)a;
    const Student *s2 = (const Student *)b;
    return s1->vruntime - s2->vruntime;
}

int main() {
    Student s[MAX_STUDENTS];
    
    // Hardcoded names for 20 students as per project specification
    const char *names[MAX_STUDENTS] = {
        "Alice", "Bob", "Charlie", "Diana", "Eve",
        "Frank", "Grace", "Hank", "Ivy", "Jack",
        "Karen", "Leo", "Mia", "Nate", "Olivia",
        "Paul", "Quinn", "Rachel", "Sam", "Tina"
    };
    
    // Weights corresponding to the request type (Issue: 3, Return: 1, Renewal: 2)
    int weights[MAX_STUDENTS] = {3, 3, 3, 1, 2, 3, 3, 1, 2, 3, 3, 1, 2, 3, 3, 1, 2, 3, 3, 3};
    
    // The request type for each student
    const char *typeNames[MAX_STUDENTS] = {
        "Issue", "Issue", "Issue", "Return", "Renewal",
        "Issue", "Issue", "Return", "Renewal", "Issue",
        "Issue", "Return", "Renewal", "Issue", "Issue",
        "Return", "Renewal", "Issue", "Issue", "Issue"
    };

    srand((unsigned int)time(NULL));

    printf("\n===== Library CFS Scheduling =====\n");
    printf("%-5s | %-10s | %-8s | %-6s | %-10s\n", "ID", "Name", "Type", "Weight", "Initial VRT");
    printf("------------------------------------------------------\n");

    /* Initialize student data */
    for(int i = 0; i < MAX_STUDENTS; i++) {
        s[i].id = i + 1;
        strncpy(s[i].name, names[i], 30);
        strncpy(s[i].typeName, typeNames[i], 10);
        s[i].weight = weights[i];
        s[i].executed = 0;
        
        // Random initial virtual runtime to simulate varied arrival states
        s[i].vruntime = rand() % 10; 
        
        printf("ID:%-2d  %-10s %-8s  Weight:%d  Initial VRT:%d\n",
               s[i].id, s[i].name, s[i].typeName, s[i].weight, s[i].vruntime);
    }

    printf("\n--- CFS Scheduling Start ---\n");
    int students_processed = 0;
    int round = 1;

    /* CFS execution simulation loop */
    while(students_processed < MAX_STUDENTS) {
        // Sort students based on the minimum virtual runtime
        qsort(s, MAX_STUDENTS, sizeof(Student), cmp);
        
        printf("\nRound %d (Sorting by lowest vruntime)\n", round++);
        
        for(int i = 0; i < MAX_STUDENTS; i++) {
            if(s[i].executed) {
                continue; // Skip already processed students
            }
            
            // Calculate time slice proportional to rule
            int slice = s[i].weight; // Burst time fully added as per logic documented
            
            printf("Processing: %-10s [%-7s] | Burst:%2d | VRT: %2d -> %2d\n",
                   s[i].name, s[i].typeName, slice, s[i].vruntime, s[i].vruntime + slice);
            
            // Update virtual runtime, pushing them back in the queue representation
            s[i].vruntime += slice;
            s[i].executed = 1;
            students_processed++;
            
            // Break to Re-sort queue with updated runtimes
            break; 
        }
    }

    printf("\n--- All Requests Completed ---\n");
    return 0;
}
