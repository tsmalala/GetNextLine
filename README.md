*This project has been created as part of the 42 curriculum by tsmalala.*

---

# get_next_line

A function that reads a line from a file descriptor, one line at a time.

---

## Description

**get_next_line** is a C function that reads and returns a single line from a file descriptor. The function can be called repeatedly to read an entire file line by line, making it useful for parsing text files, reading user input, or processing data streams.

### Goal

The primary objective of this project is to:
- Understand and manipulate **file descriptors**
- Master **dynamic memory allocation** and prevent memory leaks
- Learn to work with **static variables** to maintain state between function calls
- Handle various **buffer sizes** efficiently
- Manage **multiple file descriptors simultaneously** (bonus)

### Key Features

- Reads one line at a time from any file descriptor
- Returns the line with the terminating `\n` character (when present)
- Works with variable `BUFFER_SIZE` values (from 1 to 10,000,000+)
- Handles edge cases: empty files, files without final `\n`, stdin
- Bonus: manages multiple file descriptors concurrently without interference

### Function Prototype

```c
char *get_next_line(int fd);
```

**Parameters:**
- `fd`: The file descriptor to read from

**Return Value:**
- The line read (including `\n` if present)
- `NULL` when reaching end of file or on error

---

## Instructions

### Prerequisites
- Basic understanding of C programming

### Compilation

The `BUFFER_SIZE` can be defined at compilation time to control how many bytes are read at once:

```bash
# Compile with BUFFER_SIZE = 42
gcc -D BUFFER_SIZE=42 -Wall -Wextra -Werror \
    get_next_line.c get_next_line_utils.c your_main.c -o gnl

# Compile with BUFFER_SIZE = 1 (minimum)
gcc -D BUFFER_SIZE=1 -Wall -Wextra -Werror \
    get_next_line.c get_next_line_utils.c your_main.c -o gnl

# Compile with BUFFER_SIZE = 10000000 (large)
gcc -D BUFFER_SIZE=10000000 -Wall -Wextra -Werror \
    get_next_line.c get_next_line_utils.c your_main.c -o gnl
```

### Compilation (Bonus)

For the bonus part (multiple file descriptors):

```bash
gcc -D BUFFER_SIZE=42 -Wall -Wextra -Werror \
    get_next_line_bonus.c get_next_line_utils_bonus.c your_main.c -o gnl_bonus
```

### Files Structure

**Mandatory:**
```
get_next_line/
├── get_next_line.c          # Main function
├── get_next_line.h          # Header file
└── get_next_line_utils.c    # Utility functions
```

**Bonus:**
```
get_next_line/
├── get_next_line_bonus.c
├── get_next_line_bonus.h
└── get_next_line_utils_bonus.c
```

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd;
    char *line;

    // Open a file
    fd = open("example.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("Error opening file");
        return (1);
    }

    // Read and print each line
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);  // Don't forget to free!
    }

    close(fd);
    return (0);
}
```

### Testing

**Memory leak check with Valgrind:**
```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```
---

## Algorithm

### Overview

The get_next_line function uses a **static buffer** to accumulate data between successive calls. This allows the function to "remember" partial lines that haven't been fully read yet.

### Algorithm Selection and Justification

After analyzing several possible approaches, I chose an **accumulation-based algorithm with static memory** for the following reasons:

#### 1. **Static Variable Approach**

**Choice:** Use a static variable to store unprocessed data between function calls.

**Justification:**
- **State Preservation:** Static variables persist between function calls, allowing the function to "remember" leftover data from previous reads
- **Simplicity:** No need for complex external data structures or global variables
- **Encapsulation:** The state is private to the function, avoiding namespace pollution
- **Efficiency:** Direct access without indirection through pointers or structures

**Alternative Considered:** Using a global variable
- **Rejected because:** Global variables are harder to manage, can cause conflicts in larger programs, and violate good coding practices

#### 2. **Accumulation Strategy**

**Choice:** Read chunks of `BUFFER_SIZE` bytes and accumulate them until a newline is found.

**Justification:**
- **Flexibility:** Works with any `BUFFER_SIZE` from 1 to millions
- **Memory Efficiency:** Only allocates memory for what's actually read
- **Predictable Behavior:** Always processes data in the same systematic way

**Alternative Considered:** Reading one byte at a time
- **Rejected because:** Extremely inefficient due to excessive system calls (read() is expensive)

#### 3. **Dynamic Memory for Lines**

**Choice:** Use `malloc()` to allocate memory for each line dynamically.

**Justification:**
- **Variable Line Length:** Lines can be any length, so fixed-size buffers won't work
- **Memory Safety:** Prevents buffer overflows
- **Clean Return Value:** The caller receives a properly allocated string they can manage

#### 4. **String Manipulation Functions**

**Choice:** Implement utility functions (`ft_strjoin`, `ft_substr`, `ft_strchr`, etc.) for string operations.

**Justification:**
- **Modularity:** Each function has a single, clear responsibility
- **Reusability:** These functions can be tested independently
- **Readability:** Higher-level operations make the main algorithm clearer
- **Norminette Compliance:** Keeps function lengths under 25 lines

### Step-by-Step Algorithm

```
┌─────────────────────────────────────────────────────────────┐
│ 1. Check if there's leftover data from previous call       │
│    → If yes, start with that data                          │
│    → If no, start with empty buffer                        │
├─────────────────────────────────────────────────────────────┤
│ 2. LOOP: While no newline found in accumulated data        │
│    a. Read BUFFER_SIZE bytes from file descriptor          │
│    b. If read error → free memory and return NULL          │
│    c. If end of file (0 bytes) → break loop                │
│    d. Append new data to accumulated buffer                 │
│    e. Check if newline now present                         │
├─────────────────────────────────────────────────────────────┤
│ 3. If accumulated buffer is empty → return NULL            │
├─────────────────────────────────────────────────────────────┤
│ 4. Extract line up to (and including) newline              │
│    → If newline found: extract line, save remainder        │
│    → If no newline: return entire buffer                   │
├─────────────────────────────────────────────────────────────┤
│ 5. Return the extracted line to caller                     │
└─────────────────────────────────────────────────────────────┘
```

### Edge Cases Handled

1. **Empty file:** Returns NULL immediately
2. **File without final `\n`:** Returns last line without `\n`
3. **Very long lines:** Dynamic allocation handles any length
4. **BUFFER_SIZE = 1:** Still works, just slower (more system calls)
5. **BUFFER_SIZE > file size:** Works correctly, reads entire file in one call
6. **Multiple consecutive `\n`:** Each treated as a separate empty line
7. **Binary data in file:** Undefined behavior (documented limitation)

### Bonus: Multiple File Descriptors

**Modification:** Replace single static variable with an array:

**Justification:**
- Each file descriptor maintains independent state
- No interference between concurrent reads
- Minimal code change from mandatory version

---

## Resources

### Official Documentation

- read() - Linux man page
- open() - Linux man page
- malloc() - Linux man page
- File descriptors explained

### Articles and Tutorials

- Static Variables in C
- Memory Management in C

### 42 Resources

- 42 Norminette - Coding standard checker

### AI Usage

1. **Debugging Assistance**
   - Identifying memory leaks in initial implementation
   - Explaining Valgrind error messages

2. **Documentation**
   - Explaining complex concepts in simple terms

**How AI was used:**
- **As a debugger:** Explaining error messages and suggesting fixes

**Learning outcome:**
The use of AI significantly accelerated the learning process by providing immediate feedback and clear explanations. However, all code was written independently to ensure deep understanding of the concepts.

---

## Project Structure

### Mandatory Files

- **get_next_line.c:** Main function implementation
- **get_next_line.h:** Function prototypes and macros
- **get_next_line_utils.c:** Helper functions

### Bonus Files

- **get_next_line_bonus.c:** Extended implementation for multiple fds
- **get_next_line_bonus.h:** Bonus prototypes with MAX_FD definition
- **get_next_line_utils_bonus.c:** Same utilities (different header)

### Utility Functions

```c
size_t  ft_strlen(const char *str);
char    *ft_strchr(const char *s, int c);
char    *ft_strdup(const char *s);
char    *ft_strjoin(char const *s1, char const *s2);
char    *ft_substr(char const *s, unsigned int start, size_t len);
```

---

## Known Limitations

As documented in the 42 subject, `get_next_line()` exhibits **undefined behavior** in the following cases:

1. **File modified during reading:**
   If the file associated with the file descriptor is modified after a call to `get_next_line()` but before reaching EOF, the behavior is unpredictable.

2. **Binary files:**
   `get_next_line()` is designed for text files. Reading binary files may produce unexpected results due to:
   - Null bytes (`\0`) in the middle of data
   - Random occurrence of newline bytes (`\n`)
   - Very long or infinite sequences without newlines

These limitations are **acceptable** as per the 42 project requirements and represent realistic constraints of line-based file reading.

---

## Testing Checklist

- [x] BUFFER_SIZE = 1
- [x] BUFFER_SIZE = -42
- [x] BUFFER_SIZE = 9999
- [x] Empty file
- [x] File with one line (with `\n`)
- [x] File with one line (without `\n`)
- [x] File with multiple lines
- [x] Very long lines (10000+ characters)
- [x] Multiple consecutive newlines
- [x] Reading from stdin
- [x] Invalid file descriptor
- [x] Multiple file descriptors (bonus)
- [x] No memory leaks (Valgrind)
