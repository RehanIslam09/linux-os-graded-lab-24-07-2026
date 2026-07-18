# Question 1 - Duplicate Submission Detection and Backup

## Objective

A university Linux server stores assignment submissions from hundreds of students. The objective of this task is to design a shell script that:

1. Identifies duplicate submissions.
2. Creates a backup of unique submissions.
3. Generates a report showing the number of files processed, duplicated, and backed up.
4. Stores error messages separately.

---

## Shell Script

The solution is implemented in:

```text
duplicate_backup.sh
```

The script uses SHA-256 hashes to compare file contents. Files with identical hashes are considered duplicates. Only unique files are copied to the backup directory.

---

## Command 1 - Create Required Directories

```bash
mkdir -p submissions backup
```

### Explanation

The `mkdir` command creates the `submissions` and `backup` directories. The `-p` option prevents an error if either directory already exists.

---

## Command 2 - Create Sample Submission Files

```bash
echo "Student 1 Assignment" > submissions/student1.txt
echo "Student 2 Assignment" > submissions/student2.txt
cp submissions/student1.txt submissions/student3.txt
```

### Explanation

The `echo` commands create two unique assignment submission files using the `>` redirection operator. The `cp` command creates `student3.txt` with the same content as `student1.txt`, providing a duplicate file for testing.

---

## Command 3 - Make the Script Executable

```bash
chmod +x duplicate_backup.sh
```

### Explanation

The `chmod +x` command adds executable permission to the shell script. This allows the script to be executed directly from the terminal.

---

## Command 4 - Execute the Script

```bash
./duplicate_backup.sh
```

### Observed Output

```text
Submission Processing Report
============================
Files processed: 3
Duplicate files: 1
Files backed up: 2
```

### Explanation

The script processed three submission files. It detected one duplicate submission and copied the two unique submissions into the backup directory.

---

## Command 5 - Verify Backup Files

```bash
ls -l backup
```

### Observed Output

The backup directory contained two files:

```text
student1.txt
student2.txt
```

### Explanation

The `ls -l` command lists the files stored in the backup directory. The output confirms that only two unique files were backed up and the duplicate submission was excluded.

---

## Command 6 - Display the Processing Report

```bash
cat report.txt
```

### Observed Output

```text
Submission Processing Report
============================
Files processed: 3
Duplicate files: 1
Files backed up: 2
```

### Explanation

The `cat` command displays the contents of `report.txt`. The report confirms that three files were processed, one duplicate was detected, and two unique files were backed up.

---

## Command 7 - Display the Error Log

```bash
cat errors.log
```

### Explanation

The `cat errors.log` command displays errors generated during script execution. No errors were displayed during the test execution, indicating that the file-processing operations completed successfully.

---

## Linux Commands and Techniques Used

### `sha256sum`

The `sha256sum` command calculates a SHA-256 hash based on file contents. Files with identical contents produce identical hashes, allowing duplicate submissions to be detected even when their filenames are different.

### `cp`

The `cp` command copies unique submission files into the backup directory.

### `mkdir -p`

This command creates the required directories while avoiding errors if they already exist.

### `>`

The `>` redirection operator writes output to a file and overwrites its previous contents. It is used when initializing report and error files.

### `>>`

The `>>` operator appends output to an existing file without deleting its previous contents.

### `2>>`

File descriptor `2` represents standard error. Using `2>>errors.log` redirects error messages to a separate error log while preserving previous error messages.

### File Handling

The script uses the `-f` test to ensure that only regular files are processed. Variables containing filenames are enclosed in double quotes to safely handle filenames containing spaces.

---

## Result

The shell script successfully:

- Processed 3 submission files.
- Identified 1 duplicate submission.
- Backed up 2 unique submissions.
- Generated a processing report.
- Redirected errors to a separate error log.

The output demonstrates the use of Linux shell scripting, hashing, file handling, backup operations, and redirection.

---

## Screenshot

The `screenshots` directory contains a screenshot showing the creation of test submissions, script execution, generated report, backup directory contents, and error log verification.