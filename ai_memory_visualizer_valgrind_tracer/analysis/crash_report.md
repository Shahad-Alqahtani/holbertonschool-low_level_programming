# Crash Report: crash_example

## 1. Description of the crash

`crash_example` prints two lines and then is killed by `SIGSEGV`. Valgrind reports:

    Invalid write of size 4
       at main (crash_example.c:32)
     Address 0x0 is not stack'd, malloc'd or (recently) free'd
    Process terminating with default action of signal 11 (SIGSEGV)

The faulting instruction is the store `nums[0] = 42;` at line 32. The line `nums[0]=...` at line 34 and `free(nums)` at line 36 are never reached.

## 2. Root cause

The root cause is not the segmentation fault itself. It is that `main` dereferences a pointer that holds `NULL` without checking it.

Causal chain:

1. Line 25: `int n = 0;`
2. Line 30: `nums = allocate_numbers(n);`
3. Lines 9-10 in `allocate_numbers`: `if (n <= 0) return NULL;`. With `n = 0` the function returns `NULL` before reaching `malloc` (line 12). It is a documented, intended failure path of the function, not a bug inside it.
4. `main` never checks the return value, so `nums == NULL`.
5. Line 32: `nums[0] = 42;` is `*(nums + 0) = 42`, a 4-byte write to address `0x0`.
6. Address `0x0` is not mapped in the process address space (the first page is deliberately left unmapped), so the CPU raises a page fault and the kernel delivers `SIGSEGV`.

Evidence that `malloc` was never called: the heap summary shows `1 allocs, 0 frees`. That single allocation is the 4,096-byte stdio buffer created by `puts` (line 27), as shown by the `_IO_file_doallocate` frames in the trace.

## 3. Why the memory access is invalid

- `nums` itself is a valid object: a local variable in `main`'s stack frame.
- The memory it points to does not exist. `NULL` does not point to any object, so there is no memory object whose lifetime or bounds can be discussed. This is why Valgrind says the address is not stack'd, malloc'd or free'd.
- Stack vs heap: the pointer variable lives on the stack; the object it should have pointed to would have been on the heap (`malloc`), but it was never created. The invalid access touches neither stack nor heap, but unmapped memory at address 0.

Category of undefined behavior: **null pointer dereference** (write through a null pointer). The C standard does not define this access, and on Linux it happens to be turned into SIGSEGV deterministically. It will crash every run with the same input.

## 4. AI suggestions and critique

Possible causes suggested, with evaluation:

| Suggestion | Verdict | Reason |
|---|---|---|
| `allocate_numbers` returns NULL for `n <= 0` and `main` does not check | Correct | Lines 9-10, 30, 32 |
| `malloc` failed (out of memory) | Incorrect | `malloc` at line 12 is never reached; the function returns at line 10. Valgrind shows no such allocation |
| Stack overflow | Incorrect | Valgrind prints a generic hint about stack overflow, but the fault address is `0x0`, nowhere near the stack, and the program uses only a few bytes of stack |
| Use-after-free | Incorrect | There is no `free` before line 32 |

Possible fixes suggested, with evaluation:

| Suggestion | Verdict | Reason |
|---|---|---|
| Check `nums == NULL` before using it | Correct | Addresses the actual missing check |
| Change `n` to a positive value | Partial | Hides the symptom for this input but leaves the missing check, so any other `n <= 0` crashes again |
| Always allocate at least one element | Speculative | Changes the function's contract; not required by the code |

The generic Valgrind stack-overflow hint is a good example of text that sounds relevant but does not match the evidence here.

## 5. Suggested fix (not applied)

Check the result of `allocate_numbers` before using it:

    nums = allocate_numbers(n);
    if (nums == NULL)
    {
        printf("  allocation failed or n <= 0\n");
        return 1;
    }

    nums[0] = 42;
