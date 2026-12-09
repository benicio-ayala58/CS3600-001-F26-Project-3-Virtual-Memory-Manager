/*
 * CS3600 - Virtual Memory Manager 
 * Physical memory: 64 frames; TLB: 16 entries
 * TLB replacement: FIFO; physical page replacement: LRU
 *
 * Team Name:
 *
 * Complete the TODO functions. This starter intentionally does not
 * implement address translation or replacement algorithms.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define PAGE_SIZE 256
#define NUM_PAGES 256
#define NUM_FRAMES 64
#define TLB_SIZE 16
#define PHYSICAL_MEMORY_SIZE (NUM_FRAMES * PAGE_SIZE)

typedef struct {
    int frame_number;
    int valid;
} PageTableEntry;

typedef struct {
    int page_number;
    int frame_number;
    int valid;
    unsigned long long insertion_order; /* For FIFO among valid entries */
} TLBEntry;

static PageTableEntry page_table[NUM_PAGES];
static TLBEntry tlb[TLB_SIZE];
static int8_t physical_memory[PHYSICAL_MEMORY_SIZE];
static int frame_to_page[NUM_FRAMES]; /* -1 means unused */

/* LRU: update last_access[page] on EVERY reference, even a TLB hit. */
static unsigned long long last_access[NUM_PAGES];
static unsigned long long access_clock = 0;

/* TLB FIFO: insertion order, not most recent lookup. */
static unsigned long long tlb_insertion_clock = 0;
static int next_free_frame = 0;

static unsigned long long total_addresses = 0;
static unsigned long long page_faults = 0;
static unsigned long long tlb_hits = 0;
static FILE *backing_store = NULL;

static void initialize_memory(void);
static int get_page_number(int logical_address);
static int get_offset(int logical_address);
static int search_tlb(int page_number);
static void update_tlb(int page_number, int frame_number);
static void invalidate_tlb(int page_number);
static int search_page_table(int page_number);
static void load_page(int page_number, int frame_number);
static void update_lru(int page_number);
static int lru_page_replacement(void);
static int handle_page_fault(int page_number);
static int translate_address(int logical_address);
static void print_statistics(void);

static void initialize_memory(void)
{
    /* TODO: Initialize all page-table entries, TLB entries,
     * frame_to_page, last_access, clocks, and counters.
     */
}

static int get_page_number(int logical_address)
{
    // Page number = upper 8 bits 
    return (logical_address >> 8) & 0xFF;
}

static int get_offset(int logical_address)
{
    // Offset = lower 8 bit
    return logical_address & 0xFF;
}

static int search_tlb(int page_number)
{
    /* TODO: Return the frame on a valid hit; otherwise -1.
     * Do NOT change FIFO insertion order on a hit.
     */
    (void)page_number;
    return -1;
}

static void update_tlb(int page_number, int frame_number)
{
    /* TODO: Avoid duplicate valid entries. Reuse invalid slots.
     * If full, replace the valid entry with the oldest
     * insertion_order. Update insertion order only on insertion.
     */
    (void)page_number;
    (void)frame_number;
}

static void invalidate_tlb(int page_number)
{
    /* TODO: Invalidate ALL entries mapping the evicted page. */
    (void)page_number;
}

static int search_page_table(int page_number)
{
    if (page_table[page_number].valid) {
        /* Page is in RAM: return the frame that holds it. */
        return page_table[page_number].frame_number;
    }

    /* Page is not in RAM: -1 tells translate_address that a page
     * fault is needed to load it from BACKING_STORE.bin.
     */
    return -1;
}

static void load_page(int page_number, int frame_number)
{
    /* TODO: Seek to page_number * PAGE_SIZE in backing_store,
     * then read exactly PAGE_SIZE bytes into physical_memory
     * starting at frame_number * PAGE_SIZE. Check for errors.
     */
    (void)page_number;
    (void)frame_number;
}

static void update_lru(int page_number)
{
    /* TODO: Increment access_clock and record this page's
     * latest reference in last_access[page_number].
     * Called once for EVERY logical address, including TLB hits.
     */
    (void)page_number;
}

static int lru_page_replacement(void)
{
    /* TODO: Only called when all 64 frames are occupied.
     * 1. Find resident page with smallest last_access value.
     * 2. Invalidate its page-table entry and all TLB mappings.
     * 3. Return its frame for reuse.
     * Do not choose the oldest-loaded page (that would be FIFO).
     */
    return -1;
}

static int handle_page_fault(int page_number)
{
    /* TODO:
     * 1. Increment page_faults.
     * 2. Use next_free_frame while free frames remain;
     *    otherwise call lru_page_replacement().
     * 3. Load the page from backing_store.
     * 4. Update page_table and frame_to_page.
     * 5. Return selected frame number.
     */
    (void)page_number;
    return -1;
}

static int translate_address(int logical_address)
{
    //split the address into page number and offset. 
    int page_number = get_page_number(logical_address);
    int offset = get_offset(logical_address);
    int frame_number = search_tlb(page_number);

    if (frame_number != -1) {
        tlb_hits++;
    } else {
        frame_number = search_page_table(page_number);

        if (frame_number == -1) {
            frame_number = handle_page_fault(page_number);
        }
        update_tlb(page_number, frame_number);
    }

    int physical_address = frame_number * PAGE_SIZE + offset;
    int value = physical_memory[physical_address];

    printf("Logical Address: %d, Physical Address: %d, Value: %d\n",
           logical_address, physical_address, value);

    return physical_address;
}

static void print_statistics(void)
{
    /* TODO: Print total_addresses, page_faults, page-fault
     * rate, tlb_hits, and TLB-hit rate. Use two decimals for
     * percentages and handle zero addresses safely.
     */
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s BACKING_STORE.bin addresses.txt\n", argv[0]);
        return EXIT_FAILURE;
    }

    backing_store = fopen(argv[1], "rb");
    if (backing_store == NULL) {
        perror("Error opening backing store");
        return EXIT_FAILURE;
    }

    FILE *address_file = fopen(argv[2], "r");
    if (address_file == NULL) {
        perror("Error opening address file");
        fclose(backing_store);
        return EXIT_FAILURE;
    }

    initialize_memory();
    int logical_address;
    while (fscanf(address_file, "%d", &logical_address) == 1) {
        if (logical_address < 0 || logical_address > 65535) {
            fprintf(stderr, "Invalid logical address: %d\n", logical_address);
            fclose(address_file);
            fclose(backing_store);
            return EXIT_FAILURE;
        }
        total_addresses++;
        translate_address(logical_address);
    }

    if (ferror(address_file)) {
        perror("Error reading address file");
        fclose(address_file);
        fclose(backing_store);
        return EXIT_FAILURE;
    }

    print_statistics();
    fclose(address_file);
    fclose(backing_store);
    return EXIT_SUCCESS;
}
