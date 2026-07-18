# Question 3 - Secure File Processing Using Linux System Calls

## Objective

The objective of this task is to design the logic of a secure employee file-processing utility using Linux system calls instead of standard C library file functions.

The program must:

1. Create a file.
2. Write employee records.
3. Update specific records without rewriting the entire file.
4. Retrieve records efficiently from any location.

The solution demonstrates the use of:

- `open()`
- `write()`
- `lseek()`
- `read()`
- `close()`

---

## C Program

The solution is implemented in:

```text
employee_records.c
```

Employee data is stored using a fixed-size structure:

```c
struct Employee {
    int id;
    char name[50];
    double salary;
};
```

Because each record has a fixed size, the program can calculate the exact byte offset of any employee record.

---

## Command 1 - Compile the Program

```bash
gcc employee_records.c -o employee_records
```

### Explanation

The `gcc` command compiles `employee_records.c` and generates the executable `employee_records`. The program uses low-level Linux system calls for file operations instead of functions such as `fopen()` and `fseek()`.

---

## Command 2 - Execute the Program

```bash
./employee_records
```

### Observed Output

```text
Employee records written successfully.
Employee 2 updated successfully.
Retrieved Employee: ID=3, Name=Charlie, Salary=70000.00
File closed successfully.
```

### Explanation

The program created `employees.dat` and wrote three employee records. It then directly updated the second employee record and retrieved the third employee using calculated file offsets instead of rewriting or reading the entire file.

---

## Command 3 - Verify the Created File

```bash
ls -l employees.dat
```

### Observed Output

The execution showed the generated `employees.dat` file with restricted owner permissions.

### Explanation

The `ls -l` command displays file information and permissions. The program requests mode `0600` when creating the file, providing read and write permissions to the file owner only, subject to the process's `umask`.

---

## Role of `open()`

The program opens the employee file using:

```c
open("employees.dat", O_CREAT | O_RDWR | O_TRUNC, 0600);
```

`open()` returns a file descriptor that is used by subsequent system calls.

The flags perform the following operations:

- `O_CREAT` creates the file if it does not exist.
- `O_RDWR` opens the file for both reading and writing.
- `O_TRUNC` clears previous file contents.
- `0600` requests read and write permissions for the owner only.

---

## Role of `write()`

The `write()` system call writes employee structures directly to the file.

Because the records have a fixed size, they can be stored sequentially and their positions can later be calculated.

The same system call is also used to overwrite an individual employee record after `lseek()` positions the file offset.

---

## Role of `lseek()`

The `lseek()` system call changes the current file offset.

For example:

```c
lseek(fd, sizeof(struct Employee), SEEK_SET);
```

moves directly to the beginning of the second employee record.

The program can then overwrite only that record using `write()`. This avoids rewriting the entire file.

To access the third record, the program uses an offset equivalent to:

```c
2 * sizeof(struct Employee)
```

This provides efficient random access to fixed-size records.

---

## Role of `read()`

After `lseek()` positions the file descriptor at the required record, `read()` retrieves that record directly into an employee structure.

This allows the program to retrieve data from a specific location without sequentially reading every preceding record.

---

## Role of `close()`

The `close()` system call releases the file descriptor when file processing is complete.

Closing file descriptors is important because file descriptors are limited operating-system resources. It also ensures that the program no longer holds an unnecessary reference to the file.

---

## Efficient Record Updating

Fixed-size records allow the location of a record to be calculated using:

```text
record_offset = record_index * sizeof(struct Employee)
```

The program uses `lseek()` to move directly to this location and then uses `write()` to replace only the required record.

This is more efficient than reading and rewriting the entire file.

---

## Result

The program successfully demonstrated:

- File creation using `open()`.
- Employee record storage using `write()`.
- Direct record updates using `lseek()` and `write()`.
- Random-access record retrieval using `lseek()` and `read()`.
- Secure file creation with restricted permissions.
- Proper resource cleanup using `close()`.

---

## Screenshot

The `screenshots` directory contains a screenshot showing compilation, execution, employee record retrieval, and verification of the generated data file.