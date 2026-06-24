#include "arch.h"
#include "klib.h"
#include "kalloc.h"
#include "vm.h"

static pte* pa2pte(paddr pa)
{
    return (pte *) pa;
}

static pte* walk(pte* pgtbl, vaddr va, bool alloc)
{
    pte* root = pgtbl;
    pte* entry;

    entry = &root[va_index1(va)];
    if (!(*entry & PAGE_V)) {
        if (!alloc)
            return NULL;
        paddr pa = (paddr) alloc_page();
        if (!pa)
            return NULL;
        memset((void *) pa, 0, PAGE_SIZE);
        *entry = pa2ppn(pa) | PAGE_V;
    }
    pte* level0 = pa2pte(pte_pa(*entry));
    entry = &level0[va_index0(va)];
    return entry;
}

void map_page(pte* pgtbl, vaddr va, paddr pa, uint flags)
{
    pte* entry = walk(pgtbl, va, true);
    if (!entry)
        panic("map_page: walk failed for va=%x", va);
    if (*entry & PAGE_V)
        panic("map_page: va=%x already mapped", va);
    *entry = pa2ppn(pa) | flags | PAGE_V;
}

void unmap_page(pte* pgtbl, vaddr va, bool free)
{
    pte* entry = walk(pgtbl, va, false);
    if (!entry || !(*entry & PAGE_V))
        return;
    if (free)
        free_page((void *) pte_pa(*entry));
    *entry = 0;
}

paddr va2kernel_address(pte *pgtbl, vaddr va)
{
    pte* entry = walk(pgtbl, va, false);
    if (!entry || !(*entry & PAGE_V))
        return 0;
    return pte_pa(*entry) + va_offset(va);
}

void enable_paging(void)
{
    set_page_table(kernel_pgtbl);
}

void next_timer_interrupt(int cpu_id)
{
    uint64 *mtimecmp = (uint64 *) CLINT_MTIMECMP(cpu_id);
    uint64 *mtime    = (uint64 *) CLINT_MTIME;
    *mtimecmp = *mtime + T_INTERVAL;
}

void init_external_interrupts(void)
{
}

void init_external_irqs_in_cpu(int cpu_id)
{
}

void map_kernel_memory(pte* pgtbl)
{
    map_region(pgtbl, 0x02000000, 0x02000000, 0x1000, PAGE_R | PAGE_W);
    map_region(pgtbl, 0x10000000, 0x10000000, 0x1000, PAGE_R | PAGE_W);
    map_region(pgtbl, 0x0c000000, 0x0c000000, 0x400000, PAGE_R | PAGE_W);
    map_region(pgtbl, (vaddr) __kernel_start, (paddr) __kernel_start,
               (uint) (__kernel_end - __kernel_start),
               PAGE_R | PAGE_W | PAGE_X);
    map_region(pgtbl, (vaddr) __kernel_end, (paddr) __kernel_end,
               (uint) (__mem_end - __kernel_end),
               PAGE_R | PAGE_W);
}
