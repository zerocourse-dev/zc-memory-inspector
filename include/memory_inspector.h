/* memory_inspector.h — Memory Inspector in C
 *
 * A library of memory inspection functions that explore how C manages
 * memory: stack vs heap layout, pointer arithmetic, address formatting,
 * and allocation tracking.
 */

#ifndef MEMORY_INSPECTOR_H
#define MEMORY_INSPECTOR_H

#include <stdbool.h>
#include <stddef.h>

/* ── Types ── */

typedef enum {
    REGION_STACK,
    REGION_HEAP,
    REGION_UNKNOWN
} memory_region_t;

typedef struct {
    void* stack_addr;
    void* heap_addr;
    bool stack_is_higher;
    size_t distance;
} memory_layout_t;

typedef struct {
    size_t total_bytes;
    size_t leak_count;
} leak_report_t;

/* ── Memory Layout ── */

/* Allocate a local (stack) variable and a heap variable, then return
 * a struct describing their layout: addresses, which is higher, and
 * the distance between them.
 *
 * Example:
 *   memory_layout_t layout = inspect_layout();
 *   // layout.stack_addr != NULL
 *   // layout.heap_addr != NULL
 *   // layout.stack_is_higher == true  (on x86_64)
 */
memory_layout_t inspect_layout(void);

/* Return true if addr_a is at a higher memory address than addr_b.
 *
 * Example:
 *   int x, y;  // x declared first
 *   address_above(&x, &y);  // may be true (stack grows down)
 */
bool address_above(const void* addr_a, const void* addr_b);

/* Determine whether the stack grows downward on this platform.
 * Calls a nested helper function and compares the addresses of
 * local variables at different call depths.
 *
 * Returns true on x86_64 Linux/macOS (stack grows toward lower addresses).
 */
bool stack_grows_downward(void);

/* ── Address Formatting ── */

/* Format a pointer as a hex string (e.g., "0x7ffc012ab340") into
 * the provided buffer. Returns the number of characters written,
 * not counting the null terminator.
 *
 * Buffer must be at least 20 bytes to hold "0x" + up to 16 hex digits + '\0'.
 *
 * Example:
 *   char buf[20];
 *   int n = format_address(NULL, buf, sizeof(buf));
 *   // buf == "0x0", n == 3
 */
int format_address(const void* addr, char* buf, size_t buf_size);

/* ── Array and Pointer Inspection ── */

/* Compute the stride (bytes between consecutive elements) of an int array.
 *
 * Example:
 *   int arr[] = {10, 20, 30};
 *   measure_stride(arr, 3);  // => 4  (sizeof(int) on most platforms)
 */
size_t measure_stride(const int* arr, size_t len);

/* Demonstrate that in C, an array name decays to a pointer to its
 * first element. Returns true if arr == &arr[0].
 *
 * This always returns true in C — it demonstrates a fundamental
 * language property.
 */
bool demonstrates_array_decay(const int* arr);

/* Compute the address of element at `index` using manual pointer arithmetic.
 * Equivalent to &((char*)base)[index * elem_size].
 *
 * Example:
 *   int arr[] = {10, 20, 30};
 *   void* p = compute_element_address(arr, 2, sizeof(int));
 *   // p == &arr[2]
 */
void* compute_element_address(const void* base, size_t index, size_t elem_size);

/* ── Memory Region Detection ── */

/* Heuristic: classify an address as stack, heap, or unknown.
 * Uses inspect_layout() as a reference point. On x86_64, stack
 * addresses are typically higher than heap addresses.
 *
 * Returns REGION_UNKNOWN for NULL.
 */
memory_region_t classify_address(const void* addr);

/* ── Buffer Overflow Detection ── */

/* Compute how many bytes would overflow if src (a string) were copied
 * into a buffer of dest_size bytes. Returns 0 if no overflow.
 * Does NOT actually perform the copy — no undefined behavior.
 *
 * Example:
 *   detect_overflow("hello", 10);  // => 0  (6 bytes needed, 10 available)
 *   detect_overflow("hello", 4);   // => 2  (6 bytes needed, only 4 available)
 */
size_t detect_overflow(const char* src, size_t dest_size);

/* ── Leak Tracking ── */

/* Allocate memory using malloc and record the allocation for tracking.
 * Returns the allocated pointer (same as malloc).
 */
void* tracked_malloc(size_t size);

/* Free memory and mark it as freed in the tracker.
 * Handles double-free gracefully (no crash, just ignores).
 */
void tracked_free(void* ptr);

/* Return a report of unfreed allocations.
 * leak_count is the number of allocations not yet freed.
 * total_bytes is the sum of sizes of leaked allocations.
 */
leak_report_t get_leak_report(void);

/* Reset all tracking state. Call between test cases. */
void reset_tracker(void);

#endif /* MEMORY_INSPECTOR_H */
