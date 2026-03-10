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

static void syscall_handler (struct intr_frame *);

//Verifies the validity of a user-provred pointer
void verify_address(void* addr){
    if(addr == NULL || !is_user_vaddr(addr) || pagedir_get_page(thread_current()->pagedir, addr) == NULL){ exit(-1);
  }
}


void
syscall_init (void) 
{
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
      f->eax = exec(*(uint32_t*)(f->esp+4));
      break;
    case SYS_WAIT:                   /* Wait for a child process to die. */
      verify_address(f->esp+4);
      f->eax = wait(*(uint32_t*)(f->esp+4));
      break;
    case SYS_CREATE:                 /* Create a file. */
      break;
    case SYS_REMOVE:                 /* Delete a file. */
      break;
    case SYS_OPEN:                   /* Open a file. */
      break;
    case SYS_FILESIZE:               /* Obtain a file's size. */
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
      f->eax = write(*(uint32_t *)(f->esp + 4), *(uint32_t *)(f->esp + 8), *(uint32_t *)(f->esp + 12));
      break;
    case SYS_SEEK:                   /* Change position in a file. */
      break;
    case SYS_TELL:                   /* Report current position in a file. */
      break;
    case SYS_CLOSE:                  /* Close a file. */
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

bool create(const char* file, unsigned initial_size);
bool remove(const char* file);
int open(const char* file);
int filesize(int fd);

int read(int fd, void *buffer, unsigned int size){
  unsigned int offset = 0;
  uint8_t temp;
  //STDIN
  if(fd == 0){
    for(;(offset < size) && (temp = input_getc());offset++){
      *(uint8_t*)(buffer + offset) = temp;
    }
    return offset;
  }
  return -1;
}

int write(int fd, const void* buffer, unsigned size){
  //STDOUT
  if(fd == 1){
    putbuf(buffer, size);
    return size;
  }
  return -1;
}

void seek(int fd, unsigned position);
unsigned tell(int fd);

/* newly added for additonal*/ 
int fibonacci(int n){
  /* initial value */
  if (n == 0 || n == 1) return n;

  /* Wrong input */
  if (n < 0) return -1;

  /* 
   Be Aware of Possible overflow!
   Fibonacci[47] is above INT_MAX!
  */

  int prev = 0;

  //volatile int current = 1;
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