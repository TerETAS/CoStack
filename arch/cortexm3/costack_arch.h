//
// Costack
// Copyright 2025 TerETAS 
// Released under an MIT license. See LICENSE file. 
//

#ifndef __COSTACK_ARCH_H__
#define __COSTACK_ARCH_H__
#include "stdint.h"
#include "../../costack_core.h"

typedef struct cst_arch_save_t
{   
    uint32_t  r3_r11[9];  //r3 is a pad
    uint32_t  lr; 
}cst_arch_save_t;


void cst_coroutine_trampoline_wrapper(void);

static void* cst_init_stack_fill(void* sp_top){
    void* cur_sp = sp_top;

    cur_sp=(uint32_t *)cur_sp-10;
    ((uint32_t*)cur_sp)[9]=(uint32_t)cst_coroutine_trampoline_wrapper;
   
    return cur_sp;
}


__attribute__((noinline)) __attribute__((noreturn)) void cst_coroutine_trampoline(costack_t *task)
{
    // firt start, yield and back to caller
    uint32_t init_rt = 0xC0FFEE;
    uint32_t first_pass = cst_yield_rt(task->core, (uint32_t)&init_rt);
    while (1)
    {
        // excute task fun
        uint32_t rt = task->fun(task, first_pass);

        // if return form task yield and back to caller
        cst_yield(task->core);
        // call again do someting or not
        CST_ERROR();
    }
}





#endif

