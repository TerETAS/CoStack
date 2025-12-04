//
// Costack
// Copyright 2025 TerETAS
// Released under an MIT license. See LICENSE file.
//

#include "./costack_core.h"
#include "./arch/costack_arch_wrapper.h"


#if defined(CST_USE_GLOBAL_INSTANCE )

costack_core_t costack_core_instance = {.cur_task_tcb = &(costack_core_instance.main_task), .main_task.caller = 0};

#endif

uint32_t cst_core_init(costack_core_t *core)
{
    if (0 == core)
    {
        // error
        return -1;
    }

    core->cur_task_tcb = &(core->main_task);
    core->main_task.caller = 0;
    return 0;
}

uint32_t cst_task_init(costack_core_t *core, costack_t *task, uint32_t (*fun)(costack_t *,  uint32_t), void *stack_base, uint32_t stack_size, void *par)
{

    if (0 == core || 0 == task || 0 == stack_base || 0 == stack_size)
    {
        return -1;
    }

    task->task_sp = cst_init_stack_fill((void *)((uint32_t)stack_base + stack_size));
    task->fun = fun;
    task->sp_base = stack_base;
    task->caller = 0;
    task->fun_par = par;
    task->core = core;
    // todo: stack fill watermark
    // Initialize execution, passing its own TCB
    uint32_t rt = (uint32_t)cst_task_call(task, (uint32_t)task);
    if (rt > (uint32_t)stack_base && rt < (uint32_t)stack_base + stack_size)
    {

        if (*(uint32_t *)rt == 0xC0FFEE)
        {
            return 0;
        }
    }
    return 1;
}

uint32_t cst_context_switch_to(cst_sp_t *src_sp_saved_ptr, cst_sp_t dst_sp, uint32_t pass_rt);

uint32_t cst_task_call(costack_t *task, uint32_t pass_rt)
{
    if (NULL == task)
    {
        // error
        CST_ERROR();
    }
    if (NULL == task->core)
    {
        // error
        CST_ERROR();
    }
    if (task->core->cur_task_tcb == task)
    {
        // check call same task , not allow
        CST_ERROR();
    }
    // save caller
    task->caller = task->core->cur_task_tcb;
    // update current task
    task->core->cur_task_tcb = task;
    // switch
    uint32_t rt = cst_context_switch_to(&(task->caller->task_sp), task->task_sp, pass_rt);

    // todo check watermark

    return rt;
}

uint32_t cst_yield_rt(costack_core_t *core, uint32_t pass_rt)
{
    if (NULL == core)
    {
        // error
        CST_ERROR();
    }
    costack_t *cur_task = core->cur_task_tcb;
    if (NULL == cur_task || &(core->main_task) == cur_task)
    {
        // error
        CST_ERROR();
    }
    // get caller
    costack_t *back_task = cur_task->caller;
    // reset caller
    cur_task->caller = 0;
    // update current task
    core->cur_task_tcb = back_task;
    // back to caller
    uint32_t rt = cst_context_switch_to(&(cur_task->task_sp), back_task->task_sp, pass_rt);
    return rt;
}

uint32_t cst_yield(costack_core_t *core)
{

    return cst_yield_rt(core, 0);
}

void *cst_get_task_par(costack_core_t *core)
{
    if(NULL == core){
        // error
        CST_ERROR();
    }
    costack_t *cur_task = core->cur_task_tcb;

    return cur_task->fun_par;

}
