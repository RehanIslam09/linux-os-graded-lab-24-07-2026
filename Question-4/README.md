# Question 4 - Real-Time Log Monitoring Pipeline

## Objective

A system administrator requires a monitoring tool that continuously analyzes a log file.

The tool must:

1. Display newly added log entries in real time.
2. Extract messages containing `ERROR`.
3. Maintain a separate error report.
4. Suppress unnecessary output.

The solution uses Linux command-line tools and a command pipeline.

---

## Command 1 - Create the Log File

```bash
touch sample.log
```

### Explanation

The `touch` command creates an empty file named `sample.log` if it does not already exist. This file is used to simulate a continuously updated server log.

---

## Command 2 - Start the Real-Time Monitoring Pipeline

```bash
tail -f sample.log 2>/dev/null | grep --line-buffered "ERROR" | tee -a error_report.txt
```

### Explanation

The `tail -f` command continuously follows `sample.log` and outputs newly appended lines. The output is passed through a pipe to `grep`, which filters only lines containing `ERROR`, and `tee -a` both displays the filtered messages and appends them to `error_report.txt`.

---

## Command 3 - Generate Sample Log Entries

The following commands were executed from a second terminal:

```bash
echo "INFO Server started successfully" >> sample.log
echo "ERROR Database connection failed" >> sample.log
echo "INFO User logged in" >> sample.log
echo "ERROR Request timeout" >> sample.log
```

### Explanation

The `echo` commands simulate new server log entries. The `>>` redirection operator appends each message to `sample.log` without overwriting existing log data.

The monitoring pipeline ignores the `INFO` entries because they do not match the `grep "ERROR"` filter.

---

## Observed Real-Time Output

```text
ERROR Database connection failed
ERROR Request timeout
```

### Explanation

Only messages containing the word `ERROR` appeared in the monitoring terminal. This confirms that `grep` correctly filtered unnecessary informational messages while allowing error messages to pass through the pipeline.

---

## Command 4 - Stop Real-Time Monitoring

```text
Ctrl+C
```

### Explanation

`Ctrl+C` sends an interrupt signal to the foreground monitoring process and stops the continuous `tail -f` command after the required log entries have been observed.

---

## Command 5 - Display the Error Report

```bash
cat error_report.txt
```

### Expected Relevant Report Content

```text
ERROR Database connection failed
ERROR Request timeout
```

### Explanation

The `cat` command displays the contents of the separate error report. The error messages detected by the monitoring pipeline were appended to this file by `tee -a`.

---

## Role of `tail`

The command:

```bash
tail -f sample.log
```

uses the `-f` option to follow the file continuously.

Whenever another process appends a new log entry, `tail` outputs it immediately. This makes it suitable for real-time log monitoring.

---

## Role of Pipes

The pipe operator:

```text
|
```

connects the standard output of one command to the standard input of the next command.

The pipeline follows this data flow:

```text
sample.log
    |
    v
 tail -f
    |
    v
grep "ERROR"
    |
    v
 tee -a error_report.txt
    |
    v
 Terminal
```

This allows log data to be processed as a stream without creating unnecessary temporary files.

---

## Role of `grep`

The command:

```bash
grep --line-buffered "ERROR"
```

filters the incoming log stream and outputs only lines containing `ERROR`.

The `--line-buffered` option causes matching output to be processed line by line, which is useful for real-time monitoring pipelines.

---

## Role of Redirection

The operator:

```text
>>
```

appends data to a file without deleting existing content.

The redirection:

```bash
2>/dev/null
```

redirects standard error, represented by file descriptor `2`, to `/dev/null`.

This suppresses unnecessary diagnostic output and keeps the monitoring output clean.

---

## Role of `/dev/null`

`/dev/null` is a special Linux device that discards all data written to it.

Redirecting unwanted error output to `/dev/null` prevents irrelevant messages from appearing in the monitoring terminal.

---

## Role of `tee`

The command:

```bash
tee -a error_report.txt
```

performs two operations simultaneously:

1. Displays filtered error messages on the terminal.
2. Appends the same messages to `error_report.txt`.

This allows real-time monitoring while also maintaining a persistent report.

---

## Efficiency

The pipeline processes log entries as a continuous stream.

`tail` outputs only newly added data, `grep` immediately removes irrelevant entries, and pipes transfer data directly between processes. This avoids repeatedly reading the entire log file or creating intermediate temporary files.

---

## Result

The command pipeline successfully:

- Monitored newly added log entries in real time.
- Filtered `ERROR` messages.
- Suppressed unnecessary output.
- Displayed relevant errors immediately.
- Maintained a separate error report.

---

## Screenshot

The `screenshots` directory contains a screenshot showing two terminals. One terminal runs the real-time monitoring pipeline, while the second terminal appends new `INFO` and `ERROR` messages to the log file.