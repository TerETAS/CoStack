//
// Costack
// Copyright 2025 TerETAS
// Released under an MIT license. See LICENSE file.
//

#ifndef __COSTACK_CORE_H__
#define __COSTACK_CORE_H__

#include "stdint.h"

#define NULL 0

#define CST_ERROR() \
    do              \
    {               \
    } while (1)

typedef void *cst_sp_t;

typedef struct costack_core_t costack_core_t;
typedef struct costack_t costack_t;
struct costack_t
{
    cst_sp_t task_sp;
    costack_t *caller;
    void *sp_base;
    uint32_t (*fun)(costack_t *task, uint32_t first_pass);
    uint32_t rt;
    void *fun_par;
    costack_core_t *core;
};

struct costack_core_t
{

    costack_t *cur_task_tcb;
    costack_t main_task;
};

typedef enum cst_hook_event
{
    CST_EVENT_WAIT,
    CST_EVENT_AWAKE
} cst_hook_event;

#if defined(CST_USE_GLOBAL_INSTANCE)

extern costack_core_t costack_core_instance;

#endif

uint32_t cst_core_init(costack_core_t *core);
uint32_t cst_task_init(costack_core_t *core, costack_t *task, uint32_t (*fun)(costack_t *,  uint32_t), void *stack_base, uint32_t stack_size, void *par);
uint32_t cst_yield(costack_core_t *core);
uint32_t cst_yield_rt(costack_core_t *core, uint32_t rt);
uint32_t cst_task_call(costack_t *task, uint32_t pass_rt);
void *cst_get_task_par(costack_core_t *core);

#endif