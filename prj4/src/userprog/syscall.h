#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H

#include <stdbool.h>

#include "threads/synch.h"

typedef int pid_t;

void syscall_init (void);

/* added for project 1*/
void verify_address(void* addr);

void halt(void);
void exit(int);
int wait(pid_t pid);
bool create(const char* file, unsigned initial_size);
bool remove(const char* file);
int open(const char* file);
int filesize(int fd);
unsigned int read(int fd, void* buffer, unsigned size);
int write(int fd, const void* buffer, unsigned size);
void seek(int fd, unsigned position);
unsigned tell(int fd);
pid_t exec(const char* cmd_line);
/* added for project 2*/

/* newly added for additonal*/
int fibonacci(int n);
int max_of_four_int(int a, int b, int c,int d);
/* newly added for additonal*/

/* project 2 - Declared as extern to avoid multiple definitions */
extern struct lock filesys_lock;
void close(int fd);
/* project 2*/

#endif /* userprog/syscall.h */
