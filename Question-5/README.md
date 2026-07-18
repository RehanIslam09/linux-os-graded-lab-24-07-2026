# Question 5 - vi/vim Crash Recovery Mechanisms

## Objective

A software developer is editing a critical configuration file using `vi`. During editing, the system crashes before the latest changes are saved.

The objective of this task is to evaluate the recovery mechanisms available in `vi`/`vim`, including:

1. Swap files.
2. Undo history.
3. Registers.
4. Backup files.
5. Auto-recovery.

The task also requires proposing the most reliable recovery strategy.

---

## Configuration File

The test configuration file used for this task is:

```text
critical_config.conf
```

It contains:

```text
server_port=8080
database_host=localhost
max_connections=100
```

---

## Command 1 - Open the Configuration File

```bash
vi critical_config.conf
```

### Explanation

The `vi` command opens `critical_config.conf` for editing. During an active editing session, implementations such as Vim may create recovery information, including a swap file, depending on configuration.

---

## Command 2 - Save the File

Inside `vi`, the following command is used:

```vim
:w
```

### Explanation

The `:w` command writes the current contents of the editing buffer to the original file. Frequently saving important configuration files reduces the amount of data that may be lost after an unexpected system or editor failure.

---

## Command 3 - Check for Recoverable Files

```bash
vi -r
```

### Explanation

The `vi -r` command checks for files for which recovery information is available. If a previous editing session terminated unexpectedly and valid recovery information exists, the editor may list files that can potentially be recovered.

---

## Command 4 - Attempt Recovery of the Configuration File

```bash
vi -r critical_config.conf
```

### Observed Result

During the test, the editor displayed:

```text
E305: No swap file found for critical_config.conf
```

### Explanation

The message indicates that no recoverable swap file existed for `critical_config.conf` at the time the command was executed. This is expected because the demonstrated editing session was saved or closed without reproducing an actual system crash that left a swap file behind.

In a real abnormal termination where a valid Vim swap file remains, the recovery command can be used to attempt restoration of unsaved editing changes.

---

# Evaluation of Recovery Mechanisms

## 1. Swap Files

Vim commonly creates a swap file while a file is being edited, depending on its configuration.

The swap file contains recovery information about the current editing session. If Vim or the operating system crashes before changes are saved, the swap file may remain on disk.

When the original file is reopened, Vim can detect an existing swap file and provide recovery options.

A recovery attempt can also be made using:

```bash
vi -r critical_config.conf
```

### Evaluation

Swap files are one of the most useful mechanisms for recovering recent unsaved changes after an abnormal termination. However, successful recovery depends on valid recovery data being present.

---

## 2. Undo History

Undo history allows previous editing operations to be reversed.

During an active editing session, commands such as:

```vim
u
```

can undo recent changes.

Vim can also support persistent undo when it is enabled through configuration. Persistent undo stores undo information on disk, allowing undo history to survive between editing sessions.

### Evaluation

Undo history is valuable for reversing accidental modifications. Persistent undo provides stronger protection, but ordinary in-memory undo history alone may not survive a complete system crash.

---

## 3. Registers

Registers are internal storage locations used by vi/vim for text that has been copied, deleted, or changed.

For example, deleted or yanked text can often be retrieved from registers during an editing session.

### Evaluation

Registers are useful for restoring recently manipulated text during normal editing. However, they are not designed to be the primary mechanism for crash recovery, and their persistence depends on the editor implementation and configuration.

---

## 4. Backup Files

Vim can be configured to create backup files when existing files are modified.

A backup file stores a previous saved version of the original file.

### Evaluation

Backup files are useful if the current version becomes corrupted or incorrect. However, a backup may not contain the latest unsaved changes that existed immediately before a crash.

Therefore, backups complement swap-file recovery rather than replacing it.

---

## 5. Auto-Recovery

Vim's recovery mechanisms can use swap data left behind after an abnormal termination.

When Vim detects an existing swap file, it may warn the user and provide options to recover the interrupted editing session.

### Evaluation

Auto-recovery is particularly valuable after editor crashes or system failures because it is specifically intended to restore interrupted editing work.

The effectiveness of recovery depends on the availability and integrity of the recovery information.

---

# Comparison of Recovery Mechanisms

| Mechanism | Primary Purpose | Useful After Crash |
|---|---|---|
| Swap File | Recover interrupted editing state | Yes |
| Undo History | Reverse recent changes | Depends on persistence |
| Registers | Store copied/deleted text | Limited |
| Backup File | Preserve previous saved version | Yes |
| Auto-Recovery | Restore data from recovery information | Yes |

---

# Recommended Recovery Strategy

For a critical configuration file, the most reliable approach is to combine multiple protection mechanisms.

Immediately after a crash, swap-file recovery should be attempted first because the swap file may contain the most recent unsaved modifications.

If swap recovery is unavailable or unsuccessful, a backup file can provide access to an earlier stable version.

Persistent undo, when supported and enabled, provides additional protection by preserving editing history across sessions.

Registers can assist with recovering recently manipulated text but should not be relied upon as the primary crash-recovery mechanism.

For critical configuration files, the recommended strategy is therefore:

1. Save changes frequently.
2. Keep swap-file recovery enabled.
3. Enable persistent undo where supported.
4. Maintain backup copies.
5. Store critical configuration files in a version-control system such as Git.

Using Git provides an additional recovery layer because committed versions of the configuration file can be restored even if editor-level recovery mechanisms are unavailable.

---

## Conclusion

Swap-file recovery is generally the first mechanism to attempt after an unexpected vi/vim editing interruption because it may contain recent unsaved changes.

Backup files and persistent undo provide additional recovery options, while version control protects known stable versions over longer periods.

The test environment did not contain a recoverable swap file, as demonstrated by the `E305: No swap file found` message. This confirms that recovery using `vi -r` requires valid recovery data from a previous interrupted editing session.

---

## Screenshots

The `screenshots` directory contains screenshots showing the configuration file and the recovery attempt using `vi -r critical_config.conf`.