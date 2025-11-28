//
// Costack
// Copyright 2025 TerETAS
// Released under an MIT license. See LICENSE file.
//
#ifndef __COSTACK_H__
#define __COSTACK_H__

// configure

#ifndef CST_USE_GLOBAL_INSTANCE
#define CST_USE_GLOBAL_INSTANCE 1
#endif

// header
#include "./costack_core.h"
#include "cst_event_group.h"
#include "cst_event.h"
#include "cst_semaphore.h"

#if CST_USE_GLOBAL_INSTANCE != 0

#define cst_task_init(task, fun, stack_base, stack_size, par)          cst_task_init(&costack_core_instance, task, fun, stack_base, stack_size, par)
#define cst_yield()                                                     cst_yield(&costack_core_instance)
#define cst_yield_rt(rt)                                                cst_yield_rt(&costack_core_instance, rt)
#define cst_event_group_init(event_group, event_hook, config)           cst_event_group_init(&costack_core_instance, event_group, event_hook, config)
#define cst_event_init(event, event_hook)                               cst_event_init(&costack_core_instance, event, event_hook)
#define cst_sem_init(sem, event_hook)                                   cst_sem_init(&costack_core_instance, sem, event_hook)
#define cst_get_task_par()                                              cst_get_task_par(&costack_core_instance)

#endif

#endif