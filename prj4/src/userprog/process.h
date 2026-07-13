#ifndef USERPROG_PROCESS_H
#define USERPROG_PROCESS_H

#include "threads/thread.h"

tid_t process_execute (const char *file_name);
int process_wait (tid_t);
void process_exit (void);
void process_activate (void);

/* Return pointer of pid-mathcing child thread of current parent process */
struct thread* get_child_process(tid_t pid);

/* Project 2 */


/* return file descriptor that is associated with the given file pointer */
int allocate_fd(struct file* file_pointer);
/* deallocate file descriptor[fd] */
void deallocate_fd(int fd);
/* get file pointer via file descriptor[fd] */
struct file* get_file_via_fd(int fd);

/* Project 4 */
bool install_page (void *upage, void *kpage, bool writable);

#endif /* userprog/process.h */
