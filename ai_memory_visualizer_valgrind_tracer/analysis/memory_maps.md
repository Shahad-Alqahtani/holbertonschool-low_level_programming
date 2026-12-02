# Memory Maps

## 1. stack_example.c

### Execution points
1. `main` calls `walk_stack(0, 3)`.
2. Each call creates `marker`, calls `dump_frame("enter")`, then calls itself until `depth == 3`.
3. Each call then runs `dump_frame("exit")` and returns, from depth 3 back to depth 0.

### Deepest point of recursion (stack grows to lower addresses here)

| Frame | Local | Value | Address |
|---|---|---|---|
| walk_stack(0) | marker | 0 | 0x7ffe744f7e84 |
| walk_stack(1) | marker | 10 | 0x7ffe744f7e54 |
| walk_stack(2) | marker | 20 | 0x7ffe744f7e24 |
| walk_stack(3) | marker | 30 | 0x7ffe744f7df4 |

### Lifetimes
- Each `marker` lives from the start of its own `walk_stack` call until that call returns.
- When `walk_stack(3)` returns, the lifetime of `marker` (30) ends. Its stack frame is released and may be reused. The value is not necessarily erased, but accessing it is no longer valid.
- `local_int`, `local_buf` and `p_local` live only during one `dump_frame` call.
- `p_local` points to `local_int` in the same frame.
- The "enter" and "exit" calls of `dump_frame` at the same depth print the same addresses, but they use different objects: the first one ended and the second reused the same stack location. This reuse is not guaranteed by C.

### Heap
The program never calls `malloc`, so it has no explicit heap allocations.
