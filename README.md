# Memory Inspector in C

A ZeroCourse project for Course 1.3: Systems Programming in C & Zig (Week 1).

## What You'll Build

Implement a library of memory inspection functions that explore how C manages memory: stack vs heap layout, pointer arithmetic, address formatting, and allocation tracking.

| Function | Description |
|----------|-------------|
| `inspect_layout()` | Allocate stack and heap variables, return a struct describing their layout |
| `address_above(a, b)` | Return true if address a is higher than address b |
| `stack_grows_downward()` | Determine if the stack grows toward lower addresses |
| `format_address(addr, buf, size)` | Format a pointer as a hex string like "0x7ffc..." |
| `measure_stride(arr, len)` | Compute bytes between consecutive array elements |
| `demonstrates_array_decay(arr)` | Show that arr == &arr[0] in C |
| `compute_element_address(base, idx, size)` | Manual pointer arithmetic |
| `classify_address(addr)` | Heuristic: is this address on the stack or heap? |
| `detect_overflow(src, dest_size)` | Compute how many bytes WOULD overflow (no actual UB) |
| `tracked_malloc(size)` | malloc wrapper that records allocations |
| `tracked_free(ptr)` | free wrapper that marks allocations as freed |
| `get_leak_report()` | Report unfreed allocations |
| `reset_tracker()` | Clear all tracking state |

## Getting Started

1. Make sure you have `gcc` installed:
   ```bash
   gcc --version
   ```

2. Run the tests (they will all fail initially):
   ```bash
   make test
   ```

3. Open `src/memory_inspector.c` and implement each function.

4. Run the tests again to check your progress.

## Tips

- Start with `format_address` — it's pure string formatting, no memory concepts needed yet.
- `address_above` is a simple pointer comparison — cast to `uintptr_t` for safe comparison.
- `demonstrates_array_decay` is a one-liner: compare `arr` to `&arr[0]`.
- `measure_stride` uses pointer arithmetic: cast to `(const char*)` and subtract.
- `detect_overflow` is pure arithmetic: compare `strlen(src) + 1` to `dest_size`.
- `inspect_layout` and `stack_grows_downward` require understanding stack vs heap allocation.
- `classify_address` builds on `inspect_layout` — use it as a reference point.
- `tracked_malloc`/`tracked_free` are the most complex — manage a static array of allocation records.
- Try running `valgrind ./test_runner` locally (Linux) to see how memory debugging tools work.

## Running Tests

```bash
make test                    # Build and run all tests
make clean                   # Remove build artifacts
```
