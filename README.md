*This project has been created as part of the 42 curriculum by pnanna.*

# Get Next Line

## Description

Get Next Line is a C function that reads one line at a time from a file descriptor. The project explores static variables, buffered input, dynamic memory allocation, and memory ownership.

```c
char *get_next_line(int fd);
```

Each successful call returns a dynamically allocated, null-terminated string. The line includes its terminating newline when present. A final line without a newline is also returned. The function returns `NULL` when there is nothing left to read or an error occurs. The caller must free every returned line.

The implementation supports text files and standard input. It maintains one shared static buffer, so callers should finish reading a stream through `NULL` before using another file descriptor. Interleaved reads across multiple descriptors require separate saved state for each descriptor.

| File | Purpose |
| --- | --- |
| `get_next_line.c` | Reading, retaining buffered data, and extracting lines |
| `get_next_line_utils.c` | String and memory helpers |
| `get_next_line.h` | Function declarations, includes, and default buffer size |

## Instructions

Use a C compiler such as `cc` on a system providing `read()` and Unix file descriptors. Compile the two source files together with a program that calls `get_next_line()`.

Save this example as `main.c` in the project directory. It reads standard input and frees each returned line.

```c
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    char *line;

    line = get_next_line(STDIN_FILENO);
    while (line != NULL)
    {
        fputs(line, stdout);
        free(line);
        line = get_next_line(STDIN_FILENO);
    }
    return (0);
}
```

Compile and run the example with redirected input.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
printf 'Hello\n42\nLast line' > sample.txt
./gnl < sample.txt
```

Run `./gnl` to read interactively from standard input. On a Unix terminal, press Ctrl+D on an empty input line to signal end of input.

`BUFFER_SIZE` controls the maximum number of bytes requested in each read. Its default value is `42`, and it can be changed at compilation time.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 main.c get_next_line.c get_next_line_utils.c -o gnl
```

Omitting `-D BUFFER_SIZE=...` uses the default in the header. A nonpositive buffer size causes the function to return `NULL`.

## Algorithm

1. Validate the descriptor and buffer size. If validation fails, release the saved buffer and return `NULL`.
2. Look for a newline in the static buffer. If one is already present, extract the next line directly from the saved data.
3. Otherwise, allocate temporary storage and read in chunks of `BUFFER_SIZE`. Stop the reading batch when a newline, end of input, or a read error is encountered, or when the batch reaches its target size.
4. Join the temporary data to the saved buffer, freeing the previous allocations. If more input is needed, use the accumulated buffer length as the next batch target.
5. Find the first newline. Duplicate any following characters into the static buffer for the next call, terminate the returned line immediately after the newline, and return the original allocation. At end of input, return any remaining characters as the final line.

The static buffer preserves bytes read beyond a newline across calls. This makes forward-only reading possible while retaining the next line's initial characters. Reading in chunks limits system calls, and increasing the batch target as data accumulates reduces repeated concatenations for long lines. Splitting the existing allocation also avoids copying the returned line into another allocation.

Memory usage depends on the buffered data and temporary reading allocation. The implementation copies the remaining suffix when extracting a line, so a large buffer containing many short lines can cause repeated copying. The caller owns returned lines, while the function owns the saved suffix. Reading through `NULL` allows the function to finish releasing its saved state.

## Resources

- The supplied Get Next Line subject, version 14.3, describes the required behavior and submission format.
- `man 2 read` documents reading from a file descriptor, return values, and errors.
- `man 3 malloc` and `man 3 free` document dynamic allocation and memory release.
- `man 2 open` and `man 2 close` cover opening and closing files when integrating the function into another program.

### AI usage

AI assisted with drafting this README, explaining the existing implementation, and preparing the usage example. This disclosure covers the documentation work performed in this session. Any earlier AI assistance with the project should be documented by the author as applicable.
