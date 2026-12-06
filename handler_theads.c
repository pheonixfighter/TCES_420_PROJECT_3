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
#include <errno.h>
#include <math.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

// Common definitions
#define MAX_PROCESSES_CREATED 10
#define MAX_PHASES_PER_PROCESS 10

// function prototypes
void sleep_milliseconds(int);

// Global variables used throughout the threads
int current_process_count = 0;
pthread_mutex_t process_count_lock = PTHREAD_MUTEX_INITIALIZER;



/**
 * @brief A function designed to emulate the IO and processor threads in the main execution
 * 
 * @param args the argument required to run the code. Must be a  
 * @return void* 
 */
void* run_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;
    job* current_job = job_queue_remove(thread_data->io_queue);

    if (current_job != NULL){
        // Sleeps for the time the program is supposed to run
        sleep_milliseconds(current_job->phase_type_and_duration[current_job->current_phase]);
        // TODO: add a print statement for queue execution

        current_job->current_phase++;

        if (current_job->current_phase == current_job->num_phases){
            // move process to finished queue
            current_job->completed = 1;
            job_queue_add(thread_data->finish_queue, current_job);
        } else { // put on run queue
            job_queue_add(thread_data->run_queue, current_job);
        }
        // TODO: add print statemtnes for transition between queues
    }

    // then pull it off 
    // see task next steps
    return NULL;
}


void* io_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;

    while(current_process_count > 0 || job_queue_size(thread_data->io_queue)){

        job* next_io_job = job_queue_remove(thread_data->io_queue);
        if (next_io_job != NULL){
            // emulated the processor running
            sleep_milliseconds(next_io_job->phase_type_and_duration[next_io_job->current_phase * 2 + 1]);
            // TODO: print that the process ran on an IO thread w/ number

            // puts the job on the run queue or finish queue
            if(++next_io_job->current_phase == next_io_job->num_phases){ // checks if completed, then puts on finish queue
                next_io_job->completed = 1;
                job_queue_add(thread_data->finish_queue, next_io_job);
            } else {
                job_queue_add(thread_data->run_queue, next_io_job);
            }
            // TODO: Print the queue movement of the process to either finish or processor
        } // else do nothing
    }
    return NULL;
}

void* subission_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;
    int running_threads_submitted = 0;
    struct timespec interval_start, time_since_start;
    
    clock_gettime(CLOCK_MONOTONIC, &interval_start);

    do{
        clock_gettime(CLOCK_MONOTONIC, &time_since_start);
        if (running_threads_submitted < MAX_PROCESSES_CREATED && (time_since_start.tv_sec - interval_start.tv_sec >= 2 || running_threads_submitted == 0)){
            pthread_mutex_lock(&process_count_lock);

            int phase_number = ceil((double)rand() / RAND_MAX * MAX_PHASES_PER_PROCESS);
            job* new_job = malloc(sizeof(job));
            
            *new_job = job_generate(current_process_count++, phase_number, thread_data->thread_number);

            job_queue_add(thread_data->run_queue, new_job);
            
            pthread_mutex_unlock(&process_count_lock);
            // TODO: mention that job was submitted to CPU thread
            running_threads_submitted++;
            clock_gettime(CLOCK_MONOTONIC, &interval_start);
        } else if(job_queue_size(thread_data->finish_queue) > 0){ // Finishes jobs
            job* finished_process = job_queue_peek(thread_data->finish_queue);
            if(finished_process->creator_thread_number == thread_data->thread_number){ // terminate job case
                // TODO: PRINT THAT JOB IS FINISHED
                free(finished_process->phase_type_and_duration);
                free(finished_process);

                pthread_mutex_lock(&process_count_lock);
                current_process_count--;
                pthread_mutex_unlock(&process_count_lock);
            } // else do nothing
        } // else do nothing

    }while(current_process_count > 0 && running_threads_submitted < MAX_PROCESSES_CREATED);

    return NULL;
}

void sleep_milliseconds(int millis){
    struct timespec ts, rem;
    ts.tv_nsec = millis* 1e6;
    while(nanosleep(&ts, &rem) == -1 && errno == EINTR){
        ts = rem;
    }
}
