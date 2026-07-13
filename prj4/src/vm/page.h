#ifndef VM_PAGE_H
#define VM_PAGE_H

#include <hash.h>
#include "filesys/file.h"

enum vm_type {
    VM_FILE,   /* CODE and DATA segment */
    VM_STACK,  /* Stack and Heap segment */
    VM_SWAP   /* SWAP */
};

/* VM entry */
struct vp_entry {
    enum vm_type type;               
    void* vaddr;
    
    bool write_bit;              
    bool dirty_bit;             
    bool physical_memory;    //check if loaded in physical memory      

    struct file* file;  
    uint32_t file_offset;          
    uint32_t read_bytes;        
    uint32_t zero_bytes;        

    struct hash_elem elem;
};

void vm_init (struct hash* vm);
struct vp_entry* get_vpe_via_vaddr (void* vaddr);
bool insert_vpe (struct hash* vm, struct vp_entry* vpe);
bool delete_vpe (struct hash* vm, struct vp_entry* vpe);

bool vm_read_from_file (void* kaddr, struct vp_entry* vpe);
bool vm_load_page (struct vp_entry* vpe);
bool vm_expand_stack (void* addr);

#endif /* vm/page.h */