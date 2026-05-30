# get_next_line

get_next_line is a 42 project that consists of creating a function that reads a file descriptor line by line.

The goal is to better understand file descriptors, static variables, buffer management, and memory allocation in C.

## Features

This project implements a function that returns one line at a time from a file descriptor.

| Feature                   | Description                                                                            |
| ------------------------- | -------------------------------------------------------------------------------------- |
| Line-by-line reading      | Reads and returns the next line from a file descriptor.                                |
| Buffer management         | Uses a buffer size defined at compilation time.                                        |
| Static variable           | Keeps track of the remaining content between function calls.                           |
| Multiple file descriptors | Can handle different file descriptors independently, if the bonus part is implemented. |
| Memory allocation         | Allocates each returned line dynamically.                                              |

## Function prototype

```c
char *get_next_line(int fd);
```

The function returns the next line read from the file descriptor, including the newline character `\n` if one is found.
It returns `NULL` when there is nothing left to read or if an error occurs.

## BUFFER_SIZE

The buffer size is defined during compilation:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

You can change the value of `BUFFER_SIZE` to test different reading behaviors:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=42
-D BUFFER_SIZE=9999
```

## Usage

Include the header in your C file:

```c
#include "get_next_line.h"
```

Example:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

## Compilation

Example compilation:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

## Skills practiced

* File descriptors
* The `read` function
* Static variables
* Dynamic memory allocation
* String manipulation
* Buffer management
* Handling newline characters
* Memory leak prevention
* Bonus: managing multiple file descriptors
