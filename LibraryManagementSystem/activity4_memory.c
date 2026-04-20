#include <stdio.h>
#include <stdlib.h>

#define PAGE_SIZE 256       // bytes per page
#define VADDR_BITS 16       // 16-bit virtual address space
#define OUTER_BITS 4        // 4 bits -> 16 outer entries
#define INNER_BITS 4        // 4 bits -> 16 inner entries per table
#define OFFSET_BITS 8       // 8 bits -> 256-byte page offset

#define OUTER_SIZE 16
#define INNER_SIZE 16
#define FRAME_COUNT 64

// Struct representing a Page Table Entry
typedef struct {
    int valid;         // 1 = page loaded in memory
    int frame_number;  // physical frame number
} PTE;

// Memory structures
PTE *inner_tables[OUTER_SIZE];       // NULL until allocated on demand
int frame_bitmap[FRAME_COUNT] = {0}; // 0 = free, 1 = used

// Statistics tracking
int page_faults = 0;
int page_hits = 0;
int inner_allocs = 0;
int total_accesses = 0;

/* Returns a free physical frame by checking the bitmap, returns -1 if exhausted */
int alloc_frame() {
    for (int i = 0; i < FRAME_COUNT; i++) {
        if (frame_bitmap[i] == 0) {
            frame_bitmap[i] = 1; // Mark consumed
            return i;
        }
    }
    return -1;
}

/* Simulates standard Address Translation logic returning exactly -1 on error */
int translate_address(int va, int *pa_out) {
    total_accesses++;
    
    // Virtual Address Decomposition
    int outer_idx = (va >> (INNER_BITS + OFFSET_BITS)) & (OUTER_SIZE - 1);
    int inner_idx = (va >> OFFSET_BITS) & (INNER_SIZE - 1);
    int offset = va & ((1 << OFFSET_BITS) - 1);

    // On-Demand Inner Table Allocation
    if (inner_tables[outer_idx] == NULL) {
        inner_tables[outer_idx] = calloc(INNER_SIZE, sizeof(PTE));
        if (inner_tables[outer_idx] == NULL) {
            fprintf(stderr, "ERROR: calloc failed for inner table\n");
            return -1;
        }
        inner_allocs++;
    }

    // Page Fault and Hit Handling
    PTE *pte = &inner_tables[outer_idx][inner_idx];
    if (!pte->valid) {
        int frame = alloc_frame(); // Find a free physical frame
        if (frame == -1) {
             fprintf(stderr, "ERROR: No free physical frames remaining.\n");
             return -1;
        }
        pte->frame_number = frame;
        pte->valid = 1;
        page_faults++;
        
        *pa_out = frame * PAGE_SIZE + offset;
        return 0; // PAGE FAULT
    } else {
        page_hits++;
        *pa_out = pte->frame_number * PAGE_SIZE + offset;
        return 1; // HIT
    }
}

/* Performs memory comparison analysis matching Section 5.7 */
void print_memory_analysis() {
    int pte_size = sizeof(PTE);
    int single_level_entries = 1 << (VADDR_BITS - OFFSET_BITS); // 2^8 = 256
    
    int single_level_size = single_level_entries * pte_size; // 256 * 8 = 2048 bytes
    
    // 16 pointers for outer table, plus the allocated inner tables entries
    int two_level_size = (OUTER_SIZE * sizeof(PTE *)) + (inner_allocs * INNER_SIZE * pte_size);
    
    int saved = single_level_size - two_level_size;
    float saved_pct = ((float)saved / single_level_size) * 100.0;
    
    printf("\n--- Memory Savings Analysis ---\n");
    printf("%-25s : %d bytes\n", "Single-level table size", single_level_size);
    printf("%-25s : %d bytes (%d outer + %d inner)\n", 
           "Two-level table size", two_level_size, 
           (int)(OUTER_SIZE * sizeof(PTE *)), 
           inner_allocs * INNER_SIZE * pte_size);
    printf("%-25s : %d bytes (%.1f%%)\n", "Memory saved", saved, saved_pct);
}

int main() {
    printf("===== Book Catalog Memory Management (Two-level Paging) =====\n\n");

    // Clear outer array initially globally
    for (int i = 0; i < OUTER_SIZE; i++) {
        inner_tables[i] = NULL;
    }

    // Book records: 30 records mapped initially
    int pa = 0;
    for (int i = 0; i < 30; i++) {
        int va = i * PAGE_SIZE; // Address assignment mapping VA per record offset
        int status = translate_address(va, &pa);
        printf("Access Record %02d (VA: %04X) -> %s (PA: %04X)\n", 
               i, va, status == 0 ? "FAULT" : "HIT  ", pa);
    }
    
    // Re-accessing first 5 pages to simulate Hits appropriately
    printf("\n--- Re-accessing records 0 to 4 to establish hits ---\n");
    for (int i = 0; i < 5; i++) {
        int va = i * PAGE_SIZE;
        int status = translate_address(va, &pa);
        printf("Access Record %02d (VA: %04X) -> %s (PA: %04X)\n", 
               i, va, status == 0 ? "FAULT" : "HIT  ", pa);
    }
    
    // Evaluate Frames Occupancy
    int frames_used = 0;
    for (int i = 0; i < FRAME_COUNT; i++) {
        if (frame_bitmap[i]) frames_used++;
    }
    
    printf("\n--- Results ---\n");
    printf("Total accesses         : %d\n", total_accesses);
    printf("Page faults            : %d\n", page_faults);
    printf("Page hits              : %d\n", page_hits);
    printf("Hit rate               : %.1f%%\n", ((float)page_hits / total_accesses) * 100.0);
    printf("Frames used            : %d / %d\n", frames_used, FRAME_COUNT);
    printf("Inner tables allocated : %d\n", inner_allocs);
    
    print_memory_analysis();

    // Memory clean up sequentially
    for (int i = 0; i < OUTER_SIZE; i++) {
        if (inner_tables[i] != NULL) {
            free(inner_tables[i]);
        }
    }
    
    return 0;
}
