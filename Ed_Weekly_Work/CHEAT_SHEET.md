# C Cheat Sheet: Ed Weekly Work (Week 11 onwards)

Condensed from the Ed exercises done so far. Each topic covers the rule, a minimal pattern, and the mistake actually made.
Working code for every exercise is in `Ed_Weekly_Work/Week_11/`.

---

## 1. Pointers and arrays

| Rule | Example |
|---|---|
| An array passed to a function becomes a pointer to its first element | `void f(int *p, int len)` receives `f(arr, n)` |
| `p[i]` is the same as `*(p + i)` | `*(cur + 1)` is the next element |
| Changes made through a pointer change the caller's data | `sorting(arr, n)` sorts `main`'s array |
| Pass a pointer only when the function must **change** the caller's variable | `scanf("%d", &x)` needs `&`; `parity(number)` does not |
| `*` on a plain `int` is an error | `invalid type argument of unary '*' (have 'int')` |
| Shifting or doing maths on a pointer acts on the address, not the value | `int *num; num >> i` is an error |

**Walking an array with a pointer:**
```c
for (int *cur = p; cur < p + len; cur++) { ... *cur ... }
```

**2D char array as a parameter:** the row size must be given, as in `char names[][MAX_LEN]`. `names[i]` is the string and `names[i][j]` is one letter.

**2D grid in a 1D array:** `grid[y * width + x]`.

---

## 2. Strings

- A string is a `char` array ending in `'\0'`. A buffer of 50 holds 49 characters.
- `'\0'` is the end-of-string character. `NULL` is a null pointer. **Never mix them up.**
- **You can't use `=` or `==` on strings.** Use `strcpy(dest, src)` to copy and `strcmp(a, b)` to compare. `==` compares addresses.

| Function | Header | Does |
|---|---|---|
| `strlen(s)` | string.h | length without `'\0'` |
| `strcmp(a, b)` | string.h | `<0` if a comes first, `0` if equal, `>0` if b comes first. Case-sensitive: every capital letter sorts before every lowercase one |
| `strcasecmp(a, b)` | **strings.h** | same as `strcmp`, but ignores case (POSIX, not standard C) |
| `strcpy(d, s)` | string.h | copy (d must be big enough) |
| `strcspn(s, "\n")` | string.h | index of the first `'\n'` |
| `strchr(s, c)` | string.h | pointer to c in s, or NULL |
| `strtok(s, " \t")` | string.h | split into tokens (it modifies s) |
| `tolower(c)` / `toupper(c)` / `isdigit(c)` | ctype.h | pass `(unsigned char)c` |

**Looping over the letters of a string:**
```c
for (int j = 0; s[j] != '\0'; j++) { char letter = s[j]; }
for (char *p = s; *p != '\0'; p++) { ... *p ... }
```

**Case-insensitive compare by hand:**
```c
int j;
for (j = 0; a[j] != '\0' && b[j] != '\0'; j++) {
    int x = tolower((unsigned char)a[j]), y = tolower((unsigned char)b[j]);
    if (x != y) return x - y;
}
return tolower((unsigned char)a[j]) - tolower((unsigned char)b[j]); // "Ann" < "Anne"
```
`j` is declared **outside** the loop so it can still be used after it.

**Swapping two strings in a 2D array:**
```c
char hold[MAX]; strcpy(hold, a); strcpy(a, b); strcpy(b, hold);
```

**Replacing a character (modifies the string in place):**
```c
while (*s) { if (*s == from) *s = to; s++; }
```

---

## 3. Sorting

**Bubble sort with an early exit:**
```c
int swapped = 1;
while (swapped) {
    swapped = 0;
    for (int i = 0; i < n - 1; i++)        // n - 1: arr[i+1] must exist
        if (arr[i] > arr[i+1]) { int t = arr[i]; arr[i] = arr[i+1]; arr[i+1] = t; swapped = 1; }
}
```
One pass is **not** enough. Keep repeating passes until no swaps happen.

**qsort (stdlib.h):**
```c
qsort(base, count, sizeof(base[0]), compare);
int compare(const void *a, const void *b);   // return <0, 0, >0
```

| Elements | Inside the comparator |
|---|---|
| `int` | `int x = *(const int *)a;` |
| `double` | `double x = *(const double *)a; ... return (x > y) - (x < y);` (**not** `x - y`, which truncates 0.3 to 0) |
| `char names[n][50]` | `const char *s = (const char *)a;` (a points straight at the characters) |
| `char *names[n]` | `const char *s = *(const char **)a;` (a points at a pointer) |

---

## 4. Input and validation

- **Always check `scanf`'s return value:** `if (scanf("%d", &n) != 1) { /* bad input */ }`
- `scanf("%d\n")` **hangs**: `\n` in the format makes it wait for a non-blank line. Use `"%d"`.
- `scanf("%d")` leaves `'\n'` behind, so a following `fgets` reads an empty line.
- Limit string reads: `scanf("%49s", buf)` for a buffer of 50.
- If `scanf` fails, the bad text stays in the input. A retry loop then runs forever unless you clear it:
  ```c
  int c; while ((c = getchar()) != '\n' && c != EOF) {}
  ```
- **Reading a whole line:**
  ```c
  if (fgets(buf, sizeof buf, stdin) == NULL) { /* EOF */ }
  buf[strcspn(buf, "\n")] = '\0';     // fgets keeps the newline
  ```
- To read a single character that might be a space, read a whole line with `fgets` and take `line[0]`. `scanf(" %c")` skips spaces.

**Checking that text is one valid number, with `strtol`/`strtod`:**
```c
char *end; errno = 0;
long v = strtol(str, &end, 10);            // strtod(str, &end) for double
int ok = end != str && *end == '\0' && errno == 0;
```
- `end == str`: nothing was read (`"abc"`, `"-"`, `"."`).
- `*end != '\0'`: there was junk after the number (`"1.5"` read as a long, `"1-2"`, `"2p["`).
- `errno` is set: the number was too big.
- **Don't use `atoi`.** `atoi("abc")` quietly returns 0.

**Splitting a line into numbers:**
```c
for (char *t = strtok(str, " \t"); t; t = strtok(NULL, " \t")) { /* strtod + end check */ }
```

**Invalid inputs to test every time:** an empty line, only spaces, letters, `-`, `.`, `1-2`, `1..2`, a negative number, a value just out of range (256, -1), a huge number, a line too long for the buffer, no input at all (EOF), and too many values.

---

## 5. Command-line arguments

```c
int main(int argc, char **argv)   // ./prog file 3 4  ->  argc = 4
// argv[0] = "./prog", argv[1] = "file", argv[2] = "3", argv[3] = "4"   (all strings!)
if (argc != 4) { fprintf(stderr, "Usage: %s file X Y\n", argv[0]); return 1; }
```
- Convert the number arguments with `strtol` and the `end` check above.
- Print errors to `stderr` so they don't interfere with the checked output.

---

## 6. Bitwise operators

| Op | Meaning | Use |
|---|---|---|
| `&` | AND | `n & 1` is the lowest bit; `(n >> i) & 1` is bit i |
| `\|` | OR | set a bit: `n \| (1 << i)` |
| `^` | XOR | flip: `p ^= 1`; `x ^ x == 0` |
| `~` | NOT | clear a bit: `n & ~(1 << i)` |
| `>>` `<<` | shift | `n >> 1` divides by 2; `1 << i` is 2^i |

**Counting set bits, and parity:**
```c
int count = 0;
for (int i = 0; i < 8; i++) if ((num >> i) & 1) count++;
return count % 2;              // 0 = even, 1 = odd
```

**Traps:**
- `&&` is logical AND (true or false), not bitwise AND.
- `n & 1 == 1` means `n & (1 == 1)`, because `==` is evaluated first. Write `(n & 1) == 1`.

Example: 10 = `0000 1010` (2 set bits, even); 127 = `0111 1111` (7 set bits, odd).

---

## 7. Multi-file programs

```c
// functions.h
#ifndef FUNCTIONS_H        // include guard: stops the header being included twice
#define FUNCTIONS_H
#include <stddef.h>
#define MAX_LEN 50         // shared constants go in the header both files include
void sort_names(char names[][MAX_LEN], int n);   // prototype only, no body
#endif
```
- `#include "mine.h"` searches your own folder first. `#include <stdio.h>` searches the system headers.
- Each `.c` file includes its own header, plus the system headers it uses.
- `static` on a function makes it private to its `.c` file, so it isn't declared in the header.
- **Compile every `.c` file:** `gcc -Wall -Wextra -std=c11 main.c functions.c -o prog`
- A prototype must appear **before** the first call: either above `main`, or in a header that's included.

**Makefile (indent with a TAB):**
```make
prog: main.o median.o
	gcc -o prog main.o median.o
main.o: main.c median.h
```

---

## 8. Compiler and linker errors

| Message | Cause | Fix |
|---|---|---|
| `implicit declaration of function 'x'` | used before it was declared, or misspelled (`polarity` vs `parity`) | add a prototype or include; check the spelling |
| `undefined reference to 'x'` (linker) | declared but its `.c` file wasn't compiled | add the file to the gcc command or Makefile, or paste the function into the main file |
| `'X' undeclared` | a `#define` or variable isn't visible | put it in a header that's included |
| `assignment to expression with array type` | `arr1 = arr2` | `strcpy` or `memcpy` |
| `expected expression before ']'` | `names[i][]` | just `names[i]` |
| `invalid operands to binary >>` (`int *`) | maths on a pointer | pass and use an `int` |
| `comparison will always evaluate as 'true'` | `arr[i] != NULL` | an array's address is never NULL; fix the loop bound |
| `control reaches end of non-void function` | a code path has no `return` | add the missing `return` |
| `conflicting types for 'f'` | the prototype and definition differ | make them match exactly |
| `-Wsign-compare` | `size_t` (unsigned) compared with `int` | cast, or use matching types |

---

## 9. Classic mistakes made

- `if (x = 1)` assigns and is **always true**. Use `==`.
- An uninitialised counter (`int pol;` then `pol++`) counts from garbage. Use `int pol = 0;`.
- Use `int main(void)` with `return 0;`. Not `void main`, and not `return 1`, which means failure.
- Off by one: when the loop reads `arr[i+1]`, loop `i < n - 1`.
- C arrays have no end marker. Use `len`, not `!= NULL`.
- `exit(1)` inside a helper function kills the whole program.
- A function calculates the result but never `return`s it.
- Extra `printf("\n")` calls and missing trailing spaces fail Ed's exact-output check. **Copy the expected output character for character.**
- Unsigned vs signed: `-1 < width`, where `width` is unsigned, is **false**, because -1 becomes huge. Cast to `long` before comparing.
- Integer division truncates: `7 / 2 == 3`. That's exactly what "truncated average" means, so no `floor` is needed.
- A sum can overflow an `int`, so use `unsigned long` for large totals.

---

## 10. Algorithms

**Median:** sort first. If `n` is odd, it's `a[n/2]`. If `n` is even, it's `(a[n/2 - 1] + a[n/2]) / 2.0`. If `n == 0`, the input is invalid.

**Region max and average over a box (x, y, w, h):**
- **Valid if:** `x >= 0 && y >= 0 && x < W && y < H && w >= 1 && h >= 1 && w <= W - x && h <= H - y`. Write `w <= W - x` rather than `x + w <= W`, so the addition can't overflow.
- Loop `row = y .. y+h-1` and `col = x .. x+w-1`.
- Track `max[3]` and `sum[3]` indexed by RED/GREEN/BLUE, then `avg = sum / (w*h)`.

**Flood fill (DFS with your own stack, not recursion):**
```
push start, mark visited
while stack not empty:
    pop p, paint p in the COPY, count++
    for each of up/down/left/right neighbour n:
        if inside image && !visited[n] && colour(original[n]) == start colour:
            mark visited[n], push n
```
- Read colours from the **original** and paint the **copy**.
- Mark pixels when they're **pushed**, so the stack holds at most W*H entries. This also stops infinite loops when the fill colour equals the old colour.
- Recursion on large regions means deep call chains, which can overflow the stack.
- Using a queue instead (BFS) visits the same pixels.

---

## 11. Memory

- `malloc(n * sizeof(T))` leaves the memory uninitialised. `calloc(n, sizeof(T))` zeroes it. **Check for `NULL`.**
- Every `malloc` needs a matching `free`. Free what a library function gives you, such as `free_bmp(bmp)`.
- A VLA, `char names[n][50]`, is fine for small `n`. Check `n >= 1` first, because a size of 0 or a negative size is undefined.
- `-fsanitize=address` (Ed uses it) catches out-of-bounds access and leaks.

---

## 12. BMP images (bitmap.h)

- `Bmp bmp = read_bmp(path);` gives `bmp.width`, `bmp.height` (both **unsigned**) and `bmp.pixels[y][x][c]`.
- **Rows (y) come first**, then columns (x), then the channel: `RED 0`, `GREEN 1`, `BLUE 2`.
- `(0,0)` is the **bottom-left** corner. The file stores pixels as B,G,R, and `read_bmp` reorders them for you.
- Each row in the file is padded to a multiple of 4 bytes: `row_size = ((24*width + 31) / 32) * 4`.
- `copy_bmp(bmp)` makes a deep copy. `write_bmp(bmp, path)` saves to a file. Call `free_bmp` on every Bmp.
- RGB: (255,0,0) is red, (0,0,0) is black, (255,255,255) is white, (255,255,0) is yellow.
