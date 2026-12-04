/**
 * @file handler_theads.c
 * @author Robert Cromer
 * @brief The implementation code for the handler_threads library
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "handler_threads.h"
#include "job.h"
#include <pthread.h>
#include <time.h>

/**
 * @brief A function designed to emulate the IO and processor threads in the main execution
 * 
 * @param args the argument required to run the code. Must be a  
 * @return void* 
 */
void* run_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;
    job* current_job;
    // See if task is on the process queue
    if (job_queue_size(thread_data->run_queue)){
        current_job = job_queue_remove(thread_data->run_queue);
        
    }
    // then pull it off 
    // see task next steps
    return NULL;
}


void* io_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;

    // Check io thread
    // when available, run io task
    // see task next steps
    return NULL;
}

void* subission_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;


    return NULL;
}
