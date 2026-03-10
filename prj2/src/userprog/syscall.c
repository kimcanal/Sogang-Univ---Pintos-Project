#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"

#include "threads/vaddr.h"

//In order to terminate Pintos by calling shutdown_power_off()
#include "devices/shutdown.h"
//To check unmapped virtual memory using pagedir_get_page()
#include "userprog/pagedir.h"

#include "userprog/process.h"

#include "lib/kernel/console.h"
#include "devices/input.h"

#include <string.h>

#include "filesys/filesys.h"
#include "filesys/file.h"

// Define filesys_lock here, as it's declared extern in syscall.h
struct lock filesys_lock;
static void syscall_handler (struct intr_frame *);

//Verifies the validity of a user-provided pointer
void verify_address(void* vaddr){
    if(vaddr == NULL || !is_user_vaddr(vaddr) || pagedir_get_page(thread_current()->pagedir, vaddr) == NULL){ 
      exit(-1);
  }
}


void
syscall_init (void) 
{
  lock_init(&filesys_lock);
  intr_register_int (0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void
syscall_handler (struct intr_frame *f UNUSED)
{
  verify_address(f->esp);
  switch(*(int32_t*)(f->esp)){
    case SYS_HALT:  
      halt();                 /* Halt the operating system. */
      break;
    case SYS_EXIT:                   /* Terminate this process. */
      verify_address(f->esp+4);
      exit(*(uint32_t*)(f->esp+4));
      break;
    case SYS_EXEC:                   /* Start another process. */
      verify_address(f->esp+4);
      f->eax = exec((const char*)*(uint32_t*)(f->esp+4));
      break;
    case SYS_WAIT:                   /* Wait for a child process to die. */
      verify_address(f->esp+4);
      f->eax = wait(*(uint32_t*)(f->esp+4));
      break;
    case SYS_CREATE:                 /* Create a file. */
      verify_address(f->esp+4);
      verify_address(f->esp+8);
      f->eax = create((const char*)*(uint32_t*)(f->esp+4), *(uint32_t*)(f->esp+8));
      break;
    case SYS_REMOVE:                 /* Delete a file. */
      verify_address(f->esp+4);
      f->eax = remove((const char*)*(uint32_t*)(f->esp+4));
      break;
    case SYS_OPEN:                   /* Open a file. */
      verify_address(f->esp+4);
      f->eax = open((const char*)*(uint32_t*)(f->esp+4));
      break;
    case SYS_FILESIZE:               /* Obtain a file's size. */
      verify_address(f->esp+4);
      f->eax = filesize(*(uint32_t*)(f->esp+4));
      break;
    case SYS_READ:                   /* Read from a file. */
      verify_address(f->esp+4);
      verify_address(f->esp+8);
      verify_address(f->esp+12);
      f->eax = read((int)*(uint32_t*)(f->esp+4), (void*)*(uint32_t*)(f->esp+8), (unsigned)*(uint32_t*)(f->esp+12));
      break;
    case SYS_WRITE:                  /* Write to a file. */
      verify_address(f->esp+4);
      verify_address(f->esp+8);
      verify_address(f->esp+12);
      f->eax = write(*(uint32_t *)(f->esp + 4), (const void*)*(uint32_t *)(f->esp + 8), (unsigned int)*(uint32_t *)(f->esp + 12));
      break;
    case SYS_SEEK:                   /* Change position in a file. */
      verify_address(f->esp+4);
      verify_address(f->esp+8);
      seek(*(uint32_t *)(f->esp + 4), *(uint32_t *)(f->esp + 8));
      break;
    case SYS_TELL:                   /* Report current position in a file. */
      verify_address(f->esp+4);
      f->eax = tell(*(uint32_t *)(f->esp + 4));
      break;
    case SYS_CLOSE:                  /* Close a file. */
      verify_address(f->esp+4);
      close(*(uint32_t *)(f->esp + 4));
      break;
    /* newly added for additonal*/
    case SYS_FIBONACCI:
      verify_address(f->esp+4);
      f->eax = fibonacci(*(uint32_t*)(f->esp+4));
      break;
    case SYS_MAX_FOUR_INT:
      verify_address(f->esp+4);
      verify_address(f->esp+8);
      verify_address(f->esp+12);
      verify_address(f->esp+16);
      f->eax = max_of_four_int(*(uint32_t*)(f->esp+4), *(uint32_t*)(f->esp+8), *(uint32_t*)(f->esp+12), *(uint32_t*)(f->esp+16));
      break;
      
  }
  //printf ("system call! %d\n", *(int32_t*)(f->esp));
  //thread_exit ();
}

void halt(void){shutdown_power_off();}

// in userprog/syscall.c
void exit(int status) {
  struct thread *cur = thread_current();
  cur->exit_status = status;
  printf("%s: exit(%d)\n", cur->name, cur->exit_status);
  sema_up(&cur->exit_sema);
  thread_exit();  
}

pid_t exec(const char *cmd_line){  
  int index_of_null = strlen(cmd_line);
  for(int i = 0; i <= index_of_null; i++){
    verify_address((void *)(cmd_line + i));
  }  
  return process_execute(cmd_line);
}

int wait(pid_t pid){return process_wait(pid);}

bool create(const char* file, unsigned initial_size){
  if(file == NULL) exit(-1);
  lock_acquire(&filesys_lock);
  bool success = filesys_create(file, initial_size);
  lock_release(&filesys_lock);
  return success;
}

bool remove(const char* file){
  if(file == NULL) exit(-1);
  lock_acquire(&filesys_lock);
  bool success = filesys_remove(file);
  lock_release(&filesys_lock);
  return success;
}

int open(const char* file){
  if (file == NULL) exit(-1);
  lock_acquire(&filesys_lock);
  struct file* f = filesys_open(file);
  if (f == NULL){
    lock_release(&filesys_lock);
    return -1;
  }
  if(strcmp(thread_current()->name, file) == 0){  
    file_deny_write(f);
  }
  int fd = allocate_fd(f); 
  lock_release(&filesys_lock);
  return fd;
}

int filesize(int fd){
  struct file* f = get_file_via_fd(fd);
  if (f == NULL) exit(-1);
  lock_acquire(&filesys_lock);
  int size = file_length(f);
  lock_release(&filesys_lock);
  return size;
}

unsigned int read(int fd, void *buffer, unsigned int size){
  if(!isValidFD(fd)) exit(-1);
  unsigned int offset = 0;
  verify_address((void*)buffer);
  lock_acquire(&filesys_lock);
 
  //STDIN
  if(fd == 0){ 
    uint8_t temp;
    for(;(offset < size) && (temp = input_getc());offset++){
      *(uint8_t*)(buffer + offset) = temp;
    }
    lock_release(&filesys_lock);
    return offset;
  }
  
  struct file* f = get_file_via_fd(fd);
  if(f == NULL){
    lock_release(&filesys_lock);
    exit(-1); 
  }

  //NON-STDIN
  else{
    offset = file_read(f, buffer, size);
  }
  lock_release(&filesys_lock);
  return offset;
}

int write(int fd, const void* buffer, unsigned size){
  if (!isValidFD(fd)) exit(-1);
  verify_address((void*)buffer);
  lock_acquire(&filesys_lock);
  
  //STDOUT
  if(fd == 1){
    putbuf(buffer, size);
    lock_release(&filesys_lock);
    return size;
  }
  
  struct file* f = get_file_via_fd(fd);
  if(f == NULL){
    lock_release(&filesys_lock);
    exit(-1);
  }
  int bytes_written = file_write(f, buffer, size);
  lock_release(&filesys_lock);
  return bytes_written;
}
void close(int fd){
  lock_acquire(&filesys_lock);
  deallocate_fd(fd);
  lock_release(&filesys_lock);
} 

void seek(int fd, unsigned int position){
  struct file* f = get_file_via_fd(fd);
  if(f == NULL) exit(-1);
  lock_acquire(&filesys_lock);
  file_seek(f, position);
  lock_release(&filesys_lock);
}
unsigned tell(int fd){
  struct file* f = get_file_via_fd(fd);
  if(f == NULL) exit(-1);
  lock_acquire(&filesys_lock);
  unsigned int pos = file_tell(f);
  lock_release(&filesys_lock);
  return pos;
}

/* newly added for additonal*/ 
int fibonacci(int n){
  /* initial value */
  if (n == 0 || n == 1) return n;
  /* Wrong input */
  if (n < 0) return -1;
  int prev = 0;
  int current = 1;
  for(int i = 2; i <= n ;i++){
    int temp = current;
    current += prev;
    prev = temp;
  }
  return current;
}
/* newly added for additonal*/ 
int max_of_four_int(int num1, int num2, int num3,int num4){
  int max1 = num1 >= num2 ? num1 : num2;
  int max2 = num3 >= num4 ? num3 : num4;
  return max1 >= max2 ? max1 : max2;
}