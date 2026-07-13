#include "vm/page.h"
#include "threads/vaddr.h"
#include "threads/thread.h"
#include "threads/malloc.h"
#include "userprog/pagedir.h"
#include "filesys/file.h"
#include "userprog/process.h" /* install_page  */
#include "threads/palloc.h"   /* palloc_get_page  */
#include <string.h>

static unsigned page_hash (const struct hash_elem* p_, void* aux UNUSED) {
    const struct vp_entry* p = hash_entry (p_, struct vp_entry, elem);
    return hash_bytes (&p->vaddr, sizeof p->vaddr);
}

static bool page_less (const struct hash_elem* a_, const struct hash_elem* b_, void *aux UNUSED) {
    const struct vp_entry* a = hash_entry (a_, struct vp_entry, elem);
    const struct vp_entry* b = hash_entry (b_, struct vp_entry, elem);
    return a->vaddr < b->vaddr;
}

void vm_init (struct hash* vm) {
    hash_init (vm, page_hash, page_less, NULL);
}

struct vp_entry* get_vpe_via_vaddr (void* vaddr) {
    struct vp_entry p;
    p.vaddr = pg_round_down(vaddr);
    struct hash_elem* e = hash_find (&thread_current()->vm, &p.elem);
    if(!e) return NULL;
    else  return hash_entry (e, struct vp_entry, elem);
}

bool insert_vpe (struct hash* vm, struct vp_entry* vpe) {
    return hash_insert (vm, &vpe->elem) == NULL;
}

bool delete_vpe (struct hash* vm, struct vp_entry* vpe) {
    if (hash_delete (vm, &vpe->elem)) {
        free(vpe);
        return true;
    }
    return false;
}

bool vm_read_from_file (void* kaddr, struct vp_entry* vpe) {
    if (file_read_at (vpe->file, kaddr, vpe->read_bytes, vpe->file_offset) != (int) vpe->read_bytes) {
        return false;
    }
    memset (kaddr + vpe->read_bytes, 0, vpe->zero_bytes);
    return true;
}

/* Lazy Loading */
bool vm_load_page (struct vp_entry* vpe) {
    /* load on physical memory */
    uint8_t* kpage = palloc_get_page (PAL_USER);
    if (!kpage ) return false;
    
    if (vpe->type == VM_FILE) {
        if (!vm_read_from_file(kpage, vpe)) {
            palloc_free_page(kpage);
            return false;
        }
    } 
    else if (vpe->type == VM_SWAP) {
        /* Swap-in logic designed but implemented as placeholder */
    }
    
    /* PTE mapping */
    if (!install_page (vpe->vaddr, kpage, vpe->write_bit)) {
        palloc_free_page (kpage);
        return false;
    }
    vpe->physical_memory = true;
    return true;
}

/* Stack Growth */
bool vm_expand_stack (void *addr) {
    void *vaddr = pg_round_down(addr);
    
    struct vp_entry *vpe = malloc(sizeof(struct vp_entry));
    if (!vpe) return false;

    /* Initialize VM Entry for Stack */
    vpe->vaddr = vaddr;
    vpe->type = VM_STACK;
    vpe->write_bit = true;    
    vpe->physical_memory = true;
    vpe->dirty_bit = false;    
    vpe->file = NULL; // Anonymous Page

    /* Allocate Physical Frame */
    uint8_t* kpage = palloc_get_page(PAL_USER | PAL_ZERO);
    if (!kpage) {
        free(vpe);
        return false;
    }

    /* Mapping */
    if (!install_page(vaddr, kpage, true)) {
        palloc_free_page(kpage);
        free(vpe);
        return false;
    }

    /* Insert into Supplemental Page Table */
    if (!insert_vpe(&thread_current()->vm, vpe)) return false;

    return true;
}