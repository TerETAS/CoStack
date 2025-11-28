//
// Costack
// Copyright 2025 TerETAS
// Released under an MIT license. See LICENSE file.
//

#include "cst_semaphore.h"

int cst_sem_init(costack_core_t* core ,cst_sem_t *sem, int (*event_hook)(void *, cst_hook_event))
{

    if (NULL == sem)
    {
        return -1;
    }

    sem->sem = 0;
    sem->event_hook = event_hook;
		sem->core = core;
    return 0;
}

int cst_sem_acquire( cst_sem_t *sem)
{
		costack_t * cur_task = sem->core->cur_task_tcb;
	
    if (NULL == cur_task || NULL == sem)
    {
        return -1;
    }
    while (1)
    {

        if (sem->sem)
        {

            sem->sem -= 1;

            return 0;
        }
        else
        {

            if (sem->event_hook)
            {

                sem->event_hook(sem->hook_par, CST_EVENT_WAIT);
            }

            cst_yield(sem->core);
        }
    }
}

int cst_sem_release( cst_sem_t *sem)
{
    if (NULL == sem)
    {
        return -1;
    }
    if (sem->sem == 0xFFFFFFFF)
    {
        return -1;
    }

    sem->sem += 1;

    if (sem->event_hook)
    {
        sem->event_hook(sem->hook_par, CST_EVENT_AWAKE);
    }

    return 0;
}

int cst_sem_set_hook_par(cst_sem_t *sem, void *par)
{
    if (NULL == sem)
    {
        return -1;
    }

    sem->hook_par = par;
    return 0;
}
void *cst_sem_get_hook_par(cst_sem_t *sem)
{

    if (NULL == sem)
    {
        return 0;
    }
    return sem->hook_par;
}
