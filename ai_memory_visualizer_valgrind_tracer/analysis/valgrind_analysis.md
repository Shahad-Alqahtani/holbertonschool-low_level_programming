# Valgrind Analysis

All programs were compiled with `gcc -g -O0 -std=gnu89` and run with:

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./programs/<name>

Raw outputs are saved in `analysis/raw/`.

## 1. heap_example: memory leak (definitely lost)

- **Valgrind report:** `6 bytes in 1 blocks are definitely lost`, allocated at `person_new (heap_example.c:21)`, called from `main (heap_example.c:51)`.
- **Error type:** memory leak, definitely lost.
- **Memory object:** `alice->name`, the string "Alice" (5 chars + `'\0'` = 6 bytes), allocated with `malloc`.
- **Misuse:** `person_free_partial(alice)` (line 69) calls `free(p)` on the struct but never `free(p->name)`. After the struct is freed, the only pointer to the name is gone, so the block cannot be freed anymore: a leak due to lost ownership.
- **Contrast:** `bob` is freed correctly (`free(bob->name)` then `free(bob)`).
- **Heap counts:** `5 allocs, 4 frees`. The 5 allocations are 2 structs, 2 names and one 4,096-byte stdio buffer allocated by `printf`. The 4 frees are bob's name, bob, alice's struct and the stdio buffer released at exit. The unmatched one is alice's name.

## 2. aliasing_example: use-after-free (3 errors)

- **Memory object:** a 20-byte block (5 ints) allocated in `make_numbers` (line 12), freed by `free(a)` at line 38.
- **Cause:** `a` and `b` are aliases (same address `0x4a92080`). After `free(a)`, `b` is a dangling pointer, but the program keeps using it.

| Valgrind error | Line | Offset in block | Code |
|---|---|---|---|
| Invalid read of size 4 | 42 | 8 bytes | reads `b[2]` |
| Invalid write of size 4 | 44 | 12 bytes | `b[3] = 1234` |
| Invalid read of size 4 | 45 | 12 bytes | reads `b[3]` |

- **Lifetime violation:** the block's lifetime ended at line 38; all three accesses happen after it.
- **Note:** the program printed `b[2]=22` and did not crash. This is undefined behavior: the old value happened to still be there, so a missing crash does not mean the code is correct.
- No leak (`2 allocs, 2 frees`).

## 3. crash_example: NULL pointer dereference

- **Valgrind report:** `Invalid write of size 4` at address `0x0` (line 32), then `SIGSEGV`.
- **Memory object:** none. Valgrind says the address is "not stack'd, malloc'd or (recently) free'd", because NULL does not point to any object.
- **Misuse:** `allocate_numbers(0)` allocated nothing (heap summary shows only 1 allocation, the stdio buffer) and returned NULL. Line 32, `nums[0] = 42;`, writes through that NULL pointer.
- **Not a bug:** `4,096 bytes still reachable` comes from `puts` (line 27) through `_IO_file_doallocate`. It is the stdout buffer, still reachable, and not a leak in my code. The program died by signal before cleaning up.

## 4. stack_example: no errors

- `ERROR SUMMARY: 0 errors`.
- Each recursion level has its own `local_int`, `local_buf` and `marker`.
- Addresses decrease with depth (`...e04` -> `...dd4` -> `...da4` -> `...d74`, 0x30 = 48 bytes per frame), so the stack grows downward.
- Valgrind reports nothing because every access happens while its frame is alive.

## AI explanation that was wrong

- **What the AI said:** after seeing the `heap_example` output (only "alice" and "bob" printed), the AI claimed `person_new` was called *more than twice*.
- **Why it is wrong:** in `main`, `person_new` is called exactly twice (lines 51 and 52: alice and bob). Each call does 2 allocations (struct + name), giving 4. The fifth allocation is the stdio buffer, shown by the `_IO_file_doallocate` trace in `crash_example.out` and `stack_example.out`.
- **How I verified:** by reading `main` and counting the calls, and by comparing with the allocation traces in the other Valgrind outputs.
