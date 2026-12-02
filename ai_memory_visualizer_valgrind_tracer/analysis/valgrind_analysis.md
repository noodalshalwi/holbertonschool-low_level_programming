# Valgrind Analysis

## 1. Objective

The objective of this analysis is to use Valgrind Memcheck to identify memory-management errors, classify each issue, and connect the reported errors to the actual C code and memory behavior.

The analysis covers four programs:

- `stack_example`
- `heap_example`
- `aliasing_example`
- `crash_example`

## 2. Environment and Methodology

- Operating system: Ubuntu 22.04.5 LTS
- Valgrind version: 3.18.1
- Compiler: GCC
- Compiler flags: `-Wall -Wextra -Werror -pedantic -std=gnu89 -g`

Each program was tested using:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./program_name
```

The output was examined for invalid memory accesses, memory leaks, and other memory-management problems.

## 3. Results and Analysis

### 3.1 stack_example

**Result:** No errors detected.

Valgrind reported:

- 0 errors from 0 contexts.
- 0 bytes in use at exit.
- All heap blocks were freed.
- No memory leaks were detected.

The program demonstrates stack frames and recursion. Its local variables have automatic storage duration and are associated with their respective function calls.

The report showed one allocation and one free, totaling 1,024 bytes. This allocation is not an explicit allocation in the program's stack demonstration and should not be confused with a heap allocation written directly in the example.

**Conclusion:** Valgrind did not detect memory errors or leaks during this execution.

### 3.2 heap_example

**Result:** One definite memory leak.

Valgrind reported:

```text
6 bytes in 1 blocks are definitely lost

at malloc
by person_new (heap_example.c:21)
by main (heap_example.c:51)
```

**Classification:** Definitely lost memory / memory leak due to lost ownership.

**Affected object:** Alice's dynamically allocated name.

The `person_new` function allocates memory for the person's name. Alice's name contains five characters plus the null terminator, requiring six bytes.

The cleanup function `person_free_partial(alice)` frees the structure itself but does not free the separately allocated `alice->name`.

After the structure is freed, the program loses access to the pointer that identifies the name allocation. Consequently, the allocation remains unfreed and becomes definitely lost.

Bob's name and structure are both freed correctly.

Valgrind reported:

- Definitely lost: 6 bytes.
- Indirectly lost: 0 bytes.
- Possibly lost: 0 bytes.
- Still reachable: 0 bytes.
- Total errors: 1.

**Conclusion:** The leak results from incomplete cleanup and lost ownership of a separately allocated object.

### 3.3 aliasing_example

**Result:** Three invalid memory accesses.

The program allocates an array of five integers using `malloc`, requiring 20 bytes.

Both pointers `a` and `b` refer to the same allocation:

```c
b = a;
```

Therefore, they are aliases, not two independent allocations.

The program then calls:

```c
free(a);
```

This releases the allocation shared by both pointers. The pointer `b` must not be used to access that memory afterward.

Valgrind reported three errors:

**Error 1: Invalid read**

```text
Invalid read of size 4
at main (aliasing_example.c:42)
```

The program reads `b[2]` after the allocation has been freed.

**Error 2: Invalid write**

```text
Invalid write of size 4
at main (aliasing_example.c:44)
```

The program writes to `b[3]` after the allocation has been freed.

**Error 3: Invalid read**

```text
Invalid read of size 4
at main (aliasing_example.c:45)
```

The program reads `b[3]` again when printing its value.

**Classification:** Use-after-free.

All three errors refer to the same 20-byte allocation originally created by `make_numbers`.

Valgrind also reported:

- 0 bytes in use at exit.
- No memory leaks.
- 3 errors from 3 contexts.

The absence of a memory leak does not mean the program is memory-safe. The allocation was freed, but the program continued accessing it through a dangling pointer.

The fact that the program printed values after `free` does not make those accesses valid. Their behavior is undefined.

**Conclusion:** This example demonstrates why freeing memory through one pointer invalidates every alias referring to that allocation.

### 3.4 crash_example

**Result:** Invalid write followed by a segmentation fault.

The program initializes:

```c
int n = 0;
```

It then calls:

```c
nums = allocate_numbers(n);
```

Inside `allocate_numbers`, the condition `n <= 0` is true, so the function returns `NULL`.

Consequently, `nums` remains a null pointer.

The program then executes:

```c
nums[0] = 42;
```

This attempts to write an integer through a null pointer.

Valgrind reported:

```text
Invalid write of size 4
at main (crash_example.c:32)

Address 0x0 is not stack'd, malloc'd or (recently) free'd
```

**Classification:** NULL pointer dereference / invalid memory write.

The attempted write is four bytes because the target element has type `int`.

The invalid access causes the process to terminate with signal 11 (`SIGSEGV`).

Valgrind also reported 1,024 bytes as still reachable. The allocation trace leads to the C standard library's output buffering during `puts`, not to an explicit allocation in the example program. It is not classified as definitely lost memory.

The program never reaches `free(nums)`, but `nums` is NULL and no array allocation succeeded.

**Conclusion:** The program fails to check whether the allocation function returned a valid pointer before dereferencing it.

## 4. Summary of Findings

| Program | Issue | Location | Classification |
|---|---|---|---|
| stack_example | No detected issue | — | No errors detected |
| heap_example | Alice's name allocation is not freed | person_new, line 21; main, line 51 | Definitely lost memory |
| aliasing_example | Read through freed pointer | Line 42 | Use-after-free |
| aliasing_example | Write through freed pointer | Line 44 | Use-after-free |
| aliasing_example | Read through freed pointer | Line 45 | Use-after-free |
| crash_example | Write through NULL pointer | Line 32 | Invalid write / NULL dereference |

## 5. Critical Review of AI Explanations

AI explanations were treated as a starting point rather than as final evidence. Each explanation was checked against the source code, Valgrind output, and the memory maps documented in Task 1.

### Incorrect explanation: Freeing one alias does not affect another

A possible incorrect explanation is:

> Calling `free(a)` invalidates only `a`; pointer `b` can still access the allocated array.

This is incorrect.

Both pointers refer to the same allocated memory. Calling `free(a)` releases the underlying allocation, not just the pointer variable `a`.

Therefore, accessing the memory through `b` is also invalid.

Valgrind confirms this by reporting invalid reads and writes through `b` after the allocation was freed.

### Incorrect explanation: Zero bytes in use means no memory errors

Another incomplete explanation would be:

> If Valgrind reports zero bytes in use at exit, the program has no memory errors.

This is false.

The `aliasing_example` program reported zero bytes in use at exit and no memory leaks, but it still had three invalid memory accesses.

Leak detection and invalid-access detection identify different types of problems.

### Verification approach

The findings were independently checked by:

- Reviewing the allocation and deallocation statements.
- Following pointer aliases and object lifetimes.
- Comparing the reported source lines with the actual C code.
- Using the memory maps from Task 1 to understand where allocations and stack variables belong.

## 6. Conclusion

Valgrind revealed different memory-management behaviors across the four programs:

- `stack_example` completed without detected memory errors.
- `heap_example` demonstrated a memory leak caused by incomplete cleanup and lost ownership.
- `aliasing_example` demonstrated use-after-free through multiple aliases.
- `crash_example` demonstrated an invalid write caused by dereferencing a NULL pointer.

The analysis shows that memory safety requires more than freeing allocated memory. Programs must also preserve ownership, respect object lifetimes, validate pointers, and avoid accessing memory after it has been released.

Valgrind provides runtime evidence of memory errors, while source-code inspection and memory maps help explain why those errors occur.