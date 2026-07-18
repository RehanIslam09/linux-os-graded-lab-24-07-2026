#!/bin/bash

SUBMISSION_DIR="submissions"
BACKUP_DIR="backup"
REPORT="report.txt"
ERROR_LOG="errors.log"

mkdir -p "$BACKUP_DIR"

processed=0
duplicates=0
backed_up=0

# Clear previous report and error log
> "$REPORT"
> "$ERROR_LOG"

for file in "$SUBMISSION_DIR"/*; do
    if [ ! -f "$file" ]; then
        continue
    fi

    processed=$((processed + 1))

    # Calculate SHA-256 hash of the current file
    hash=$(sha256sum "$file" 2>>"$ERROR_LOG" | awk '{print $1}')

    # Check whether a file with the same content
    # has already been backed up
    is_duplicate=0

    for backup_file in "$BACKUP_DIR"/*; do
        if [ -f "$backup_file" ]; then
            backup_hash=$(sha256sum "$backup_file" 2>>"$ERROR_LOG" | awk '{print $1}')

            if [ "$hash" = "$backup_hash" ]; then
                is_duplicate=1
                break
            fi
        fi
    done

    if [ "$is_duplicate" -eq 1 ]; then
        duplicates=$((duplicates + 1))
    else
        cp "$file" "$BACKUP_DIR/" 2>>"$ERROR_LOG"
        backed_up=$((backed_up + 1))
    fi
done

{
    echo "Submission Processing Report"
    echo "============================"
    echo "Files processed: $processed"
    echo "Duplicate files: $duplicates"
    echo "Files backed up: $backed_up"
} > "$REPORT"

cat "$REPORT"