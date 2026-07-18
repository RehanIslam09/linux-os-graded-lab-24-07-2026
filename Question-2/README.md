# Question 2 - Child Process Monitoring and Zombie Prevention

## Objective

A web server can become unresponsive when excessive or unresponsive child processes remain active. The objective of this task is to design a C program that:

1. Creates child processes using `fork()`.
2. Monitors their execution.
3. Prevents zombie processes.
4. Terminates unresponsive child processes using appropriate signals.

---

## C Program

The solution is implemented in:

```text
process_monitor.c
```

The program creates three child processes. Two children complete normally, while the third child intentionally sleeps for a longer period to simulate an unresponsive process.

The parent process monitors the children using `waitpid()` and terminates a child that remains active beyond the monitoring period.

---

## Command 1 - Compile the Program

```bash
gcc process_monitor.c -o process_monitor
```

### Explanation

The `gcc` command compiles the C source file `process_monitor.c`. The `-o process_monitor` option creates an executable file named `process_monitor`.

---

## Command 2 - Execute the Program

```bash
./process_monitor
```

### Observed Output

An execution produced output similar to:

```text
Child 1 started with PID 2713
Child 2 started with PID 2714
Child 3 started with PID 2715
Child 3 simulating unresponsive process...
Child 1 completed normally.
Child 2 completed normally.
Child PID 2713 was collected successfully.
Child PID 2714 was collected successfully.
Child PID 2715 is still running. Sending SIGTERM.
All child processes have been handled.
```

The process IDs are assigned dynamically by Linux and may be different during another execution.

### Explanation

The program created three child processes using `fork()`. The first two children completed normally and were collected by the parent, while the third remained active and was terminated using `SIGTERM`.

---

## Process Creation Using `fork()`

The `fork()` system call creates a new process by duplicating the calling process.

After a successful call:

- The child process receives a return value of `0`.
- The parent process receives the PID of the newly created child.
- A negative return value indicates that process creation failed.

The program stores each child PID so the parent can monitor each process individually.

---

## Monitoring Using `waitpid()`

The parent process uses:

```c
waitpid(pid, &status, WNOHANG);
```

The `waitpid()` function checks the state of a specific child process.

The `WNOHANG` option prevents the parent from blocking indefinitely. If the child is still running, `waitpid()` returns `0`, allowing the parent to take further action.

---

## Preventing Zombie Processes

A zombie process occurs when a child terminates but its parent does not collect its exit status.

The program uses `waitpid()` to collect terminated children. This removes their process-table entries and prevents zombie processes from accumulating.

---

## Signal Handling and Process Termination

If a child process is still running after the monitoring period, the parent sends:

```c
kill(pid, SIGTERM);
```

`SIGTERM` requests graceful process termination and allows a process to perform cleanup before exiting.

If a process does not respond to `SIGTERM`, the program can use:

```c
kill(pid, SIGKILL);
```

`SIGKILL` forces immediate termination and cannot be ignored or handled by the target process.

After termination, `waitpid()` is used to reap the child and prevent it from becoming a zombie.

---

## How Process Creation, Waiting, and Signals Work Together

`fork()` creates independent child processes that can perform server tasks concurrently.

The parent stores the PIDs of the children and monitors them using `waitpid()`. Completed children are reaped to prevent zombie processes.

If a child remains active beyond the expected execution period, the parent identifies it as potentially unresponsive and sends `SIGTERM`. If graceful termination fails, `SIGKILL` can force termination.

Together, these mechanisms allow the parent process to manage child lifecycles, prevent zombie processes, and stop unresponsive processes from consuming system resources.

---

## Result

The program successfully demonstrated:

- Child process creation using `fork()`.
- Process monitoring using `waitpid()`.
- Zombie prevention by collecting terminated children.
- Detection of a long-running child process.
- Termination of the unresponsive child using `SIGTERM`.

---

## Screenshot

The `screenshots` directory contains a screenshot showing program compilation and execution, including normal child completion and termination of the simulated unresponsive child.