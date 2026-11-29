# Valgrind Analysis

## Commands used

I used the following commands to run the programs with Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./heap_example
```

```bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./aliasing_example
```

## 1. heap_example.c

### Issue 1: memory leak

- **Type:** Memory leak ("definitely lost"), a leak due to lost ownership.
- **Memory object:** Alice's name (`"Alice"`).
- **Allocated at (line):** Line 21, where `malloc(len + 1)` allocates memory for the name.
- **Cause:** The program frees Alice's `Person` struct using `person_free_partial()`, but it does not free `alice->name` first. After the struct is freed, the pointer to the name is lost, so the allocated memory cannot be reached anymore.

The leaked memory is exactly 6 bytes because `"Alice"` contains 5 characters plus the null terminator.

Bob's struct and name are both freed correctly.

`person_new()` allocates both blocks (the struct and its name) on the heap and hands ownership to `main()`, so `main()` must free `p->name` first, then `p`. The leak happens when `person_free_partial(alice)` runs (line 69): the name is still allocated, but its only pointer was inside the freed struct.

Valgrind showed 5 allocs, 4 frees and 1,066 bytes allocated in total. "still reachable" was 0 bytes. The only leaked block was Alice's name.

## 2. aliasing_example.c

All three issues are use-after-free errors. This program had no memory leaks (2 allocs, 2 frees). No use of uninitialized memory was reported for either program.

### Issue 1: invalid read (line 42)

- **Type:** Invalid read of size 4.
- **Memory object:** The allocated array of five integers (20 bytes).
- **Cause:** The program reads `b[2]` after `free(a)` has already released the array. Since `b` points to the same allocation as `a`, accessing it after the memory is freed is invalid.

### Issue 2: invalid write (line 44)

- **Type:** Invalid write of size 4.
- **Memory object:** The same freed array.
- **Cause:** The statement `b[3] = 1234` tries to write to memory that has already been released.

### Issue 3: invalid read (line 45)

- **Type:** Invalid read of size 4.
- **Memory object:** The same freed array.
- **Cause:** The last `printf()` tries to read `b[3]` after the invalid write. The write does not make the memory valid again.

All three errors happen because `a` and `b` point to the same allocation, and the program continues using `b` after freeing that allocation.

## 3. AI mistake and correction

**What the AI said:** The exact leak size depends on the platform and additional allocations.

**Why it was wrong:** The leaked block is requested with `malloc(len + 1)`, so for "Alice" it is always 6 bytes. Other allocations change the total memory used, not the size of this leak.

**Correction:** The leak is exactly 6 bytes: Alice's name. My run showed 1,066 bytes allocated in total, but only these 6 bytes were lost.

## AI usage

I used an AI assistant to help understand Valgrind's messages, review my explanations and format this file. I compared its answers with my own program output and corrected the parts that did not match my results.
