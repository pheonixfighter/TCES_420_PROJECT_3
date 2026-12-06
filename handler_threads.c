/**
 * @file handler_threads.c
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

/**
 * @brief An enum representing the three different types of queues
 * 
 */
typedef enum{
    CPU, 
    IO, 
    Finish
}queue_type_t;

// function prototypes
void sleep_milliseconds(int);
void print_transfer(int, int, queue_type_t, queue_type_t);
void print_process_execution(int, queue_type_t, int);
double calculate_running_time();

// Global variables used throughout the threads
int zero_processes = 1; // A boolean flag that is used to indicate that no processes have been submitted yet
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

    while(current_process_count > 0 || zero_processes){
        if (current_job != NULL){
            // Sleeps for the time the program is supposed to run
            sleep_milliseconds(current_job->phase_type_and_duration[current_job->current_phase]);
            print_process_execution(
                current_job->id, 
                CPU, 
                thread_data->thread_number
            );

            current_job->current_phase++;

            if (current_job->current_phase == current_job->num_phases){
                // move process to finished queue
                current_job->completed = 1;
                job_queue_add(thread_data->finish_queue, current_job);
                print_transfer(
                    current_job->id, 
                    thread_data->thread_number, 
                    CPU, 
                    Finish
                );
            } else { // put on IO queue
                job_queue_add(thread_data->run_queue, current_job);
                print_transfer(
                    current_job->id,
                    thread_data->thread_number, 
                    CPU, 
                    IO
                );
            }
        }
    }
    return NULL;
}


void* io_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;

    while(current_process_count > 0 || zero_processes){

        job* next_io_job = job_queue_remove(thread_data->io_queue);
        if (next_io_job != NULL){
            // emulated the processor running
            sleep_milliseconds(next_io_job->phase_type_and_duration[next_io_job->current_phase * 2 + 1]);
            print_process_execution(
                next_io_job->id, 
                IO, 
                thread_data->thread_number
            );

            // puts the job on the run queue or finish queue
            if(++next_io_job->current_phase == next_io_job->num_phases){ // checks if completed, then puts on finish queue
                next_io_job->completed = 1;
                job_queue_add(thread_data->finish_queue, next_io_job);
                print_transfer(
                    next_io_job->id,
                    thread_data->thread_number,
                    IO, 
                    Finish
                );
            } else {
                job_queue_add(thread_data->run_queue, next_io_job);
                print_transfer(
                    next_io_job->id, 
                    thread_data->thread_number, 
                    IO, 
                    CPU
                );
            }
        } // else do nothing
    }
    return NULL;
}
 
void* submission_thread(void* args){ 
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
            zero_processes = zero_processes && 0; // disable the zero_processes flag

            pthread_mutex_unlock(&process_count_lock);
            printf("[%.10lf] Process %d has been created and submitted to CPU thread", calculate_running_time(), new_job->id);
            running_threads_submitted++;
            clock_gettime(CLOCK_MONOTONIC, &interval_start);
        } else if(job_queue_size(thread_data->finish_queue) > 0){ // Finishes jobs
            job* finished_process = job_queue_peek(thread_data->finish_queue);
            if(finished_process->creator_thread_number == thread_data->thread_number){ // terminate job case
                printf("[%.10lf] Process %d has been completed.", 
                    calculate_running_time(), 
                    finished_process->id
                );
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


double calculate_running_time(){ 
    struct timespec current_time;
    return current_time.tv_sec + (double)current_time.tv_nsec * 1e-9;
}

char* evaluate_processor_medium_type(queue_type_t theQueueType){
    switch (theQueueType) {
        CPU:
        return "CPU";
        IO:
        return "IO";
        Finish:
        return "Finish";
        default:
        return "";
    }
}

void print_transfer(
    int thePID,
    int theThreadNumber,
    queue_type_t theHandlerType, 
    queue_type_t theDestinationType
){
    printf(
        "[%.10lf] PID %d has finished on %s handler %d and is being moved to the %s Queue", 
        calculate_running_time(), 
        thePID, 
        evaluate_processor_medium_type(theHandlerType),
        theThreadNumber, 
        evaluate_processor_medium_type(theDestinationType)
    );
}

void print_process_execution(int thePID, queue_type_t theHandlerType, int theThreadNumber){
    printf("[%.10lf] Process %d is executing on %s handler %d",
        calculate_running_time(),
        thePID, 
        evaluate_processor_medium_type(theHandlerType), 
        theThreadNumber
    );
}
