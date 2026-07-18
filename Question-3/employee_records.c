#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

struct Employee {
    int id;
    char name[50];
    double salary;
};

int main() {
    int fd;

    struct Employee employees[] = {
        {1, "Alice", 50000},
        {2, "Bob", 60000},
        {3, "Charlie", 70000}
    };

    fd = open(
        "employees.dat",
        O_CREAT | O_RDWR | O_TRUNC,
        0600
    );

    if (fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (write(fd, employees, sizeof(employees)) == -1) {
        perror("write");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Employee records written successfully.\n");

    /* Update second employee directly */
    struct Employee updated = {2, "Bob", 65000};

    if (lseek(fd, sizeof(struct Employee), SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (write(fd, &updated, sizeof(updated)) == -1) {
        perror("write");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Employee 2 updated successfully.\n");

    /* Retrieve third employee directly */
    struct Employee retrieved;

    if (lseek(fd, 2 * sizeof(struct Employee), SEEK_SET) == -1) {
        perror("lseek");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (read(fd, &retrieved, sizeof(retrieved)) == -1) {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf(
        "Retrieved Employee: ID=%d, Name=%s, Salary=%.2f\n",
        retrieved.id,
        retrieved.name,
        retrieved.salary
    );

    close(fd);

    printf("File closed successfully.\n");

    return 0;
}