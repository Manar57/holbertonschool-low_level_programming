# Memory Maps

## 1. stack_example.c

### Stack frames

The program calls `walk_stack()` four times in total:

- `walk_stack(0, 3)`
- `walk_stack(1, 3)`
- `walk_stack(2, 3)`
- `walk_stack(3, 3)`

Each call has its own stack frame and its own local variables.

The `marker` value is calculated using `depth * 10`:

| depth | marker |
|---|---:|
| 0 | 0 |
| 1 | 10 |
| 2 | 20 |
| 3 | 30 |

Each `walk_stack()` call also calls `dump_frame()` twice (on enter and on exit). `stack_example.c` does not use `malloc()`, so its local variables are not on the heap.

### Variable lifetimes

`local_int`, `local_buf`, and `p_local` are local variables inside `dump_frame()`.

Their lifetime ends when `dump_frame()` returns. Each time the function is called, new local variables are created.

The `marker` variable belongs to `walk_stack()`, so it stays alive until its own `walk_stack()` call returns.

`p_local` points to `local_int`, so they are aliases inside the same frame. `p_local` is not used after `dump_frame()` returns.

The "enter" and "exit" calls at the same depth may show the same address, but they are different variables with different lifetimes.

These local variables have automatic storage and, in this program, live in stack frames (the C standard guarantees their lifetime, not their physical location). They stop being valid when their function returns, even if the old bytes are still in memory.

## 2. aliasing_example.c

### Stack and heap, step by step

The function `make_numbers(5)` allocates memory for five integers using `malloc()`.

The array contains:

```text
[0, 11, 22, 33, 44]
```

The array is stored in the heap, while the pointers `a` and `b` are local variables in `main()` and are stored as part of its stack frame.

| Step | a | b | Heap state |
|---|---|---|---|
| Before malloc | NULL | NULL | No array allocated |
| After `malloc` and return | Points to array | NULL | 5 integers allocated |
| After `b = a` | Points to array | Same address as `a` | Both point to the same array |
| After `free(a)` | Invalid to use | Invalid to use | Array memory released |
| After reading `b[2]` | Invalid to use | Invalid to use | Use-after-free |
| After writing `b[3]` | Invalid to use | Invalid to use | Use-after-free |
| After reading `b[3]` | Invalid to use | Invalid to use | Use-after-free |

### Aliasing and ownership

When the program executes:

```c
b = a;
```

both pointers refer to the same memory location. This is called aliasing.

No new memory is allocated when assigning `b = a`. Only the address is copied.

The array was allocated by `make_numbers()`, but after its address is returned, `main()` is responsible for freeing it.

Both pointers refer to the same allocation, so the memory should only be freed once.

The array's lifetime starts at `malloc()` (line 12) and ends at `free(a)` (line 38). It survives the return of `make_numbers()`, but after line 38 both `a` and `b` are dangling pointers.

### Use-after-free

After executing:

```c
free(a);
```

the allocated memory is released. However, `free()` does not automatically set `a` or `b` to NULL.

The program then tries to read and write through `b`:

```c
printf("  reading b[2]=%d\n", b[2]);

b[3] = 1234;

printf("  wrote b[3]=%d\n", b[3]);
```

These are invalid memory accesses because the array has already been freed.

There are three invalid accesses:

1. Reading `b[2]`.
2. Writing to `b[3]`.
3. Reading `b[3]` in the last `printf()`.

This is called use-after-free. It causes undefined behavior, meaning the program may print unexpected values, crash, or appear to work normally.

## 3. AI mistake and correction

### What the AI said

The AI said there were two invalid operations: reading `b[2]` and writing to `b[3]`.

### Why it was wrong

It missed the last `printf()` statement:

```c
printf("  wrote b[3]=%d\n", b[3]);
```

This statement also reads from the freed memory.

### Correction

There are three invalid accesses, not two. Valgrind can report all three.

Also, `free(a)` does not make `b` NULL. Both pointers must be treated as invalid after the allocation is freed, and neither should be used to access that memory.

## AI usage

I used an AI assistant to explain the programs, prepare a reference draft, review my own text and format this file.
