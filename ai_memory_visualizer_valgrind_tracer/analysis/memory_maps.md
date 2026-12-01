# AI Memory Visualizer – Memory Maps and Analysis

## 1. Introduction

This report analyzes the memory behavior of three C programs:

- `stack_example.c`
- `aliasing_example.c`
- `heap_example.c`

The purpose of this project is to understand how memory is allocated, accessed, and released during program execution.

The analysis focuses on:

- Stack frames and recursive function calls.
- Heap allocation using `malloc()`.
- Pointer relationships and aliasing.
- Memory lifetime and deallocation.
- Use-after-free errors.
- Memory leaks.
- Reviewing and correcting AI-generated memory explanations.

## 2. Environment and Methodology

### 2.1 Compilation Environment

The programs were compiled using GCC with the provided Makefile.

The compiler flags were:

```bash
-Wall -Wextra -Werror -pedantic -std=gnu89 -g
```

These options enable compiler warnings, treat warnings as errors, enforce stricter language checks, use GNU89 C mode, and include debugging information.

### 2.2 Methodology

The following steps were performed:

1. Inspected the source code of each program.
2. Compiled the programs using the provided Makefile.
3. Executed the programs normally without Valgrind.
4. Recorded the program output and observed memory addresses.
5. Used AI assistance to create initial conceptual memory maps.
6. Reviewed the AI explanations against the source code and actual program output.
7. Corrected inaccurate or incomplete interpretations.

**Note:** The memory addresses shown in this report are observations from one execution. They may change between program runs.

---

## 3. Stack Memory Analysis – stack_example.c

### 3.1 Program Overview

The program demonstrates stack memory behavior through recursive function calls.

It contains two important functions:

- `walk_stack()`: Calls itself recursively until the depth reaches 3.
- `dump_frame()`: Creates and prints local variables for each function call.

The program starts with:

```c
walk_stack(0, 3);
```

### 3.2 Recursive Function Calls

Each recursive call creates a separate active stack frame.

The calls are nested in the following order:

```text
main()
  |
  +-- walk_stack(depth = 0)
        |
        +-- walk_stack(depth = 1)
              |
              +-- walk_stack(depth = 2)
                    |
                    +-- walk_stack(depth = 3)
```

When the deepest call finishes, the functions return in reverse order:

```text
walk_stack(depth = 3) returns
walk_stack(depth = 2) returns
walk_stack(depth = 1) returns
walk_stack(depth = 0) returns
main() returns
```

### 3.3 Stack Memory Map

Each active `walk_stack()` call has its own local variable named `marker`.

Each call to `dump_frame()` also creates its own local variables:

- `local_int`
- `local_buf`
- `p_local`

Conceptual stack layout while all four recursive calls are active:

```text
+-------------------------------+
| walk_stack(depth = 3)          |
| marker = 30                    |
+-------------------------------+
| walk_stack(depth = 2)          |
| marker = 20                    |
+-------------------------------+
| walk_stack(depth = 1)          |
| marker = 10                    |
+-------------------------------+
| walk_stack(depth = 0)          |
| marker = 0                     |
+-------------------------------+
| main()                         |
+-------------------------------+
```

This is a conceptual representation of active function calls, not an exact physical memory layout.

The `dump_frame()` function also creates a temporary stack frame whenever it is called. Its local variables stop existing when that call returns.

### 3.4 Observed Results

The program printed the following values:

| Depth | marker | local_int | local_buf[0] |
|---:|---:|---:|:---:|
| 0 | 0 | 100 | A |
| 1 | 10 | 101 | B |
| 2 | 20 | 102 | C |
| 3 | 30 | 103 | D |

The output showed that each recursive call had different memory addresses for its local variables.

For example, at depth 0:

```text
local_int = 100
local_buf[0] = A
marker = 0
```

At depth 3:

```text
local_int = 103
local_buf[0] = D
marker = 30
```

The pointer `p_local` had the same address as `local_int` because it points to that variable:

```c
int *p_local = &local_int;
```

Therefore:

```text
p_local == &local_int
```

for each execution of `dump_frame()`.

### 3.5 Memory Lifetime

- Local variables exist during the lifetime of their function call.
- Each recursive call has its own independent `marker`.
- Variables inside `dump_frame()` stop existing when that function returns.
- The `marker` variable remains valid while its corresponding `walk_stack()` call is active.
- When a recursive call returns, its stack frame is no longer active.

### 3.6 Heap Analysis

This program does not explicitly allocate memory using `malloc()` or `calloc()`.

Therefore, the example focuses on stack memory, function calls, and recursion rather than dynamic heap allocation.

---

## 4. Aliasing and Use-After-Free Analysis – aliasing_example.c

### 4.1 Program Overview

This program demonstrates pointer aliasing and an intentional use-after-free error.

It uses `malloc()` to allocate an integer array and then assigns the same address to two pointers.

### 4.2 Heap Allocation

The function `make_numbers()` allocates memory:

```c
arr = (int *)malloc((size_t)n * sizeof(int));
```

The program uses:

```c
n = 5;
```

The array is initialized with the following values:

```text
Index:  0   1   2   3   4
Value:  0  11  22  33  44
```

The local pointer `arr` belongs to the function's stack frame, while the allocated array belongs to the heap.

When `make_numbers()` returns, the local pointer variable stops existing, but the allocated heap memory remains allocated.

The returned address is assigned to `a` in `main()`.

### 4.3 Pointer Aliasing

The program performs:

```c
a = make_numbers(n);
b = a;
```

The assignment `b = a` copies the pointer value, not the array itself.

Therefore, both pointers refer to the same heap allocation.

Conceptual memory map before `free()`:

```text
STACK                         HEAP

+-----------+                 +----------------------+
| a         |---------------->| 0  11  22  33  44    |
+-----------+                 +----------------------+
| b         |-----------------^
+-----------+
| n = 5     |
+-----------+
```

This relationship is called **aliasing**.

Both pointers access the same allocated array.

### 4.4 Observed Results Before free()

The program printed:

```text
a=0x562675ab06b0 b=0x562675ab06b0 a[2]=22 b[2]=22
```

The addresses of `a` and `b` were identical.

Both `a[2]` and `b[2]` returned 22 because they refer to the same array.

### 4.5 Use-After-Free

The program then executes:

```c
free(a);
```

This releases the allocated array.

However, the program continues to use `b`:

```c
printf("reading b[2]=%d\n", b[2]);
b[3] = 1234;
```

These operations access memory after its allocation has been released.

They demonstrate two types of use-after-free:

- **Use-after-free read:** Reading `b[2]`.
- **Use-after-free write:** Writing to `b[3]`.

Conceptual memory map after `free(a)`:

```text
STACK                         HEAP

+-----------+                 +----------------------+
| a         |                 | Released allocation  |
+-----------+                 +----------------------+
| b         |----------------> No longer valid
+-----------+
| n = 5     |
+-----------+
```

The allocation has been released. Neither pointer can safely be used to access the former array.

### 4.6 Observed Results After free()

The program produced:

```text
after free(a): b=0x562675ab06b0 (dangling)
reading b[2]=404141670
wrote b[3]=1234
```

The read produced a different value from the original 22.

This value is not reliable or guaranteed. The memory has already been released, so accessing it produces undefined behavior.

The program may print unexpected values, crash, or behave differently in another execution.

The fact that the program continued running does not mean the operations were safe.

### 4.7 Memory Lifetime

- The array is allocated in the heap by `malloc()`.
- The array remains allocated after `make_numbers()` returns.
- `a` and `b` refer to the same allocation.
- `free(a)` releases the allocation.
- Accessing the former array through `b` after that point is invalid.
- The program does not allocate a second array when it assigns `b = a`.

**Important:** A pointer must not be treated as valid just because its old address can still appear in output. After the pointed-to object's lifetime ends, its pointer value is not safe to rely on under the C language rules.

---

## 5. Heap Allocation and Memory Leak Analysis – heap_example.c

### 5.1 Program Overview

This program demonstrates multiple heap allocations using a structure named `Person`.

The structure contains:

```c
typedef struct Person
{
    char *name;
    int age;
} Person;
```

Each `Person` contains:

- A pointer to a dynamically allocated name.
- An integer representing age.

### 5.2 Memory Allocation

The function `person_new()` allocates memory for the structure:

```c
Person *p = (Person *)malloc(sizeof(Person));
```

It then calculates the length of the name and allocates a separate memory block:

```c
p->name = (char *)malloc(len + 1);
```

The extra byte is required for the null terminator `\0`.

For example:

```text
"Alice" = 5 characters + 1 null terminator
"Bob"   = 3 characters + 1 null terminator
```

Therefore, each person requires two separate heap allocations:

1. One allocation for the `Person` structure.
2. One allocation for the name string.

### 5.3 Creating Alice and Bob

The program creates two people:

```c
alice = person_new("Alice", 30);
bob = person_new("Bob", 41);
```

This results in four heap allocations.

Conceptual memory map:

```text
STACK                         HEAP

+-------------+               +------------------+
| alice       |-------------->| Alice Person     |
+-------------+               | age = 30         |
                              | name pointer ----+----+
+-------------+               +------------------+    |
| bob         |-------------->| Bob Person       |    |
+-------------+               | age = 41         |    |
                              | name pointer ----+--+ |
                              +------------------+  | |
                                                    | |
                              +------------------+  | |
                              | "Alice\0"        |<-+ |
                              +------------------+    |
                              +------------------+    |
                              | "Bob\0"          |<---+
                              +------------------+
```

The pointers `alice` and `bob` are local variables in `main()`, while the structures and strings are allocated in the heap.

### 5.4 Observed Memory Addresses

The program printed:

```text
alice=0x55aae894e6b0 name=0x55aae894e6d0 age=30
bob=0x55aae894e6f0 name=0x55aae894e710 age=41
```

These addresses show that each structure and its name occupy separate allocations.

The observed allocations were:

| Allocation | Observed address |
|---|---|
| Alice structure | `0x55aae894e6b0` |
| Alice name | `0x55aae894e6d0` |
| Bob structure | `0x55aae894e6f0` |
| Bob name | `0x55aae894e710` |

These addresses are specific to this execution.

### 5.5 Memory Deallocation

The program releases Bob's memory using:

```c
free(bob->name);
free(bob);
```

This correctly releases both allocations.

However, Alice is released using:

```c
person_free_partial(alice);
```

The function contains:

```c
free(p);
```

It releases the structure but does not release the separately allocated name string.

As a result:

- Alice's structure is released.
- Alice's name allocation remains unreleased.
- Bob's name and structure are both released.

### 5.6 Memory Leak

The program intentionally leaves Alice's name allocation unreleased.

This is a **memory leak**.

Conceptual final memory state:

```text
ALLOCATION                 FINAL STATE

Alice structure            Released
Alice name                 Leaked
Bob structure              Released
Bob name                   Released
```

There were four successful heap allocations in the normal execution path:

- Three allocations were released.
- One allocation was not released.

### 5.7 Correct Deallocation

A complete cleanup function should release the name before releasing the structure:

```c
static void person_free(Person *p)
{
    if (!p)
        return;

    free(p->name);
    free(p);
}
```

The name must be freed first because the structure contains the pointer needed to access that allocation.

---

## 6. AI Analysis Review and Corrections

AI assistance was used to generate initial explanations and conceptual memory maps.

The generated explanations were reviewed against the source code and observed program output.

### 6.1 Incorrect Interpretation: Aliasing

An incomplete explanation could claim:

"After free(a), pointer b still contains the old address, so the program can continue reading the array."

This interpretation is misleading.

**Correction:**

Although the program printed the old-looking address of `b`, the allocated array had already been released.

The program must not access the array through `b`.

Reading `b[2]` and writing `b[3]` after `free(a)` are undefined behavior.

The observed output does not establish that the memory is still valid.

### 6.2 Incorrect Interpretation: Heap Ownership

Another possible mistake is assuming that freeing a structure automatically frees memory referenced by its pointer members.

**Correction:**

Calling:

```c
free(p);
```

releases only the memory block pointed to by `p`.

It does not automatically release the separate allocation referenced by `p->name`.

Therefore, the name must be freed explicitly before the structure is released.

### 6.3 Verification Method

The corrections were checked by:

- Inspecting the actual `malloc()` and `free()` calls.
- Comparing pointer addresses printed by the programs.
- Following the program's execution order.
- Tracking the lifetime of each allocation.
- Distinguishing observed behavior from guaranteed C language behavior.

---

## 7. Final Conclusions

The three programs demonstrate different memory management concepts.

| Program | Main concept | Observed issue or behavior |
|---|---|---|
| `stack_example.c` | Stack frames and recursion | Independent local variables per call |
| `aliasing_example.c` | Aliasing and heap lifetime | Use-after-free read and write |
| `heap_example.c` | Multiple heap allocations | Memory leak |

### Key Lessons

1. Every active function call has its own local variables and stack frame.
2. Recursive calls create separate instances of local variables.
3. `malloc()` allocates memory dynamically in the heap.
4. Assigning one pointer to another copies the address, not the allocated data.
5. Multiple pointers can refer to the same allocation.
6. Calling `free()` releases an allocation, not every pointer that refers to it.
7. Accessing memory after it has been freed causes undefined behavior.
8. Dynamically allocated memory must be released explicitly.
9. Freeing a structure does not automatically free separately allocated pointer members.
10. AI-generated explanations must be reviewed against source code and actual program behavior.

**Overall conclusion:** Understanding memory addresses, pointer relationships, and object lifetimes is essential for writing safe C programs and preventing memory errors.