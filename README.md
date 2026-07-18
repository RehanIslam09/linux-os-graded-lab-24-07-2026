# Linux and Operating Systems - Graded Lab Assignment

## Overview

This repository contains my solutions for the **Graded Lab Assignment (Modules 5-10)** covering Linux commands, shell scripting, process management, Linux system calls, command pipelines, and vi/vim recovery mechanisms.

The assignment consists of five questions. Each question is organized into a separate directory containing the required source code or commands, execution outputs, screenshots, generated files, and detailed explanations.

---

## Repository Structure

```text
linux-os-graded-lab-24-07-2026/
│
├── README.md
│
├── Question-1/
│   ├── duplicate_backup.sh
│   ├── submissions/
│   ├── backup/
│   ├── report.txt
│   ├── errors.log
│   ├── output.txt
│   ├── screenshots/
│   └── README.md
│
├── Question-2/
│   ├── process_monitor.c
│   ├── process_monitor
│   ├── output.txt
│   ├── screenshots/
│   └── README.md
│
├── Question-3/
│   ├── employee_records.c
│   ├── employee_records
│   ├── employees.dat
│   ├── output.txt
│   ├── screenshots/
│   └── README.md
│
├── Question-4/
│   ├── sample.log
│   ├── error_report.txt
│   ├── output.txt
│   ├── screenshots/
│   └── README.md
│
└── Question-5/
    ├── critical_config.conf
    ├── output.txt
    ├── screenshots/
    └── README.md
```

---

# Question 1 - Duplicate Submission Detection and Backup

## Objective

Design a shell script for processing student assignment submissions on a Linux server.

The script performs the following tasks:

- Identifies duplicate submissions.
- Creates backups of unique submissions.
- Generates a processing report.
- Stores error messages separately.

## Concepts Demonstrated

- Bash shell scripting
- SHA-256 file hashing
- Duplicate file detection
- File and directory handling
- Backup operations
- Standard output and error redirection
- Linux commands such as `sha256sum`, `cp`, `mkdir`, and `cat`

The solution is available in the [`Question-1`](./Question-1) directory.

---

# Question 2 - Child Process Monitoring and Zombie Prevention

## Objective

Design a C program that simulates the management of child processes in a server environment.

The program:

- Creates child processes using `fork()`.
- Monitors child execution using `waitpid()`.
- Prevents terminated children from becoming zombie processes.
- Detects a simulated unresponsive child process.
- Terminates the unresponsive process using an appropriate signal.

## Concepts Demonstrated

- Process creation using `fork()`
- Parent and child processes
- Process IDs
- Process monitoring using `waitpid()`
- Non-blocking process checks using `WNOHANG`
- Zombie process prevention
- Signals such as `SIGTERM` and `SIGKILL`
- Process termination using `kill()`

The solution is available in the [`Question-2`](./Question-2) directory.

---

# Question 3 - Secure File Processing Using Linux System Calls

## Objective

Design a C program that manages employee records using low-level Linux system calls instead of standard C library file functions.

The program:

- Creates a data file.
- Writes employee records.
- Updates a specific record without rewriting the entire file.
- Retrieves a record directly from a specific file location.
- Properly closes the file descriptor.

## Concepts Demonstrated

- `open()`
- `write()`
- `lseek()`
- `read()`
- `close()`
- File descriptors
- Fixed-size records
- Random file access
- File permissions
- Efficient record updates

The solution is available in the [`Question-3`](./Question-3) directory.

---

# Question 4 - Real-Time Log Monitoring Pipeline

## Objective

Design a Linux command pipeline that continuously monitors a server log file.

The pipeline:

- Displays newly added log entries in real time.
- Filters entries containing `ERROR`.
- Stores detected errors in a separate report file.
- Suppresses unnecessary diagnostic output.

## Concepts Demonstrated

- `tail -f`
- `grep`
- `grep --line-buffered`
- `tee`
- Linux pipes (`|`)
- Append redirection (`>>`)
- Standard error redirection (`2>`)
- `/dev/null`
- Real-time stream processing

The solution is available in the [`Question-4`](./Question-4) directory.

---

# Question 5 - vi/vim Crash Recovery Mechanisms

## Objective

Evaluate recovery mechanisms available when editing a critical configuration file using vi/vim and an unexpected system or editor failure occurs before changes are saved.

The evaluated mechanisms include:

- Swap files
- Undo history
- Persistent undo
- Registers
- Backup files
- Auto-recovery

The solution also discusses a recommended recovery strategy for critical configuration files.

## Concepts Demonstrated

- vi/vim file editing
- File saving using `:w`
- Recovery attempts using `vi -r`
- Swap-file recovery
- Undo history
- Registers
- Backup files
- Persistent undo
- Version control as an additional recovery mechanism

The test recovery attempt produced:

```text
E305: No swap file found for critical_config.conf
```

This occurred because the demonstrated editing session did not end through an actual unexpected crash that left a recoverable swap file. The result and its significance are explained in detail in the Question 5 documentation.

The solution is available in the [`Question-5`](./Question-5) directory.

---

# Compilation

The C programs used in Questions 2 and 3 were compiled using GCC.

## Question 2

```bash
gcc process_monitor.c -o process_monitor
./process_monitor
```

## Question 3

```bash
gcc employee_records.c -o employee_records
./employee_records
```

---

# Documentation

Each question directory contains its own `README.md` with:

- The objective of the question.
- Commands that were executed.
- Observed outputs.
- Brief explanations after each command or execution.
- Explanation of the Linux commands, system calls, and techniques used.
- Final results and observations.

Each directory also contains an `output.txt` file documenting the execution results.

---

# Screenshots

Screenshots of command execution and program output are stored inside the `screenshots` directory of each respective question.

The screenshots provide evidence of:

- Shell script execution and duplicate detection.
- Child process creation and monitoring.
- Linux system-call-based file processing.
- Real-time log monitoring using a command pipeline.
- vi/vim configuration file editing and recovery testing.

---

# Summary

| Question | Topic | Main Concepts |
|---|---|---|
| Question 1 | Duplicate Submission Processing | Shell scripting, SHA-256, backups, redirection |
| Question 2 | Process Management | `fork()`, `waitpid()`, signals, zombie prevention |
| Question 3 | Linux File System Calls | `open()`, `read()`, `write()`, `lseek()`, `close()` |
| Question 4 | Real-Time Log Monitoring | `tail`, `grep`, pipes, `tee`, `/dev/null` |
| Question 5 | vi/vim Recovery | Swap files, undo history, registers, backups, recovery |

---

## Conclusion

This assignment demonstrates practical Linux and operating-system concepts through shell scripting, C programming, process management, low-level file operations, command pipelines, and editor recovery mechanisms.

The solutions include executable programs and commands, observed outputs, screenshots, generated files, and explanations of the underlying concepts used in each task.