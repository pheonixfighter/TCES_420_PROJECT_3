/**
 * @file job_queue.c
 * @author Robert Cromer
 * @brief Contains the implementation code for the job_queue header
 * @version 0.1
 * @date 2026-11-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "job_queue.h"
#include "job.h"
#include <stdlib.h>

job_queue job_queue_init(){
    job_queue new_queue;
    new_queue.size = 0;
    new_queue.data = malloc(QUEUE_BASE_BACKING_SIZE * sizeof(*new_queue.data));
    return new_queue;
}

void job_queue_add(job_queue* theQueue, job * theJob){
    
}

job job_queue_remove(job_queue * theQueue){

}

int job_queue_size(job_queue * theQueue){
    
}