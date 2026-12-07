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
int processes_created = 0, processes_finished = 0;
int next_pid = 0;
int submission_threads_finished = 0;
pthread_mutex_t process_count_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t finished_process_count_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t submission_threads_finished_lock = PTHREAD_MUTEX_INITIALIZER;

struct timespec zero;



/**
 * @brief A function designed to emulate the IO and processor threads in the main execution
 * 
 * @param args the argument required to run the code. Must be a  
 * @return void* 
 */
void* run_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;

    while(processes_created == 0 || processes_created > processes_finished || submission_threads_finished < SUBMISSION_THREAD_COUNT){
        job* current_job = job_queue_remove(thread_data->run_queue);
        if (current_job != NULL){
            // Sleeps for the time the program is supposed to run
            print_process_execution(
                current_job->id, 
                CPU, 
                thread_data->thread_number
            );
            sleep_milliseconds(current_job->phase_type_and_duration[current_job->current_phase * 2]);

            current_job->current_phase++;

            if (current_job->current_phase == current_job->num_phases){
                // move process to finished queue
                current_job->completed = 1;
                print_transfer(
                    current_job->id, 
                    thread_data->thread_number, 
                    CPU, 
                    Finish
                );
                job_queue_add(thread_data->finish_queue, current_job);
            } else { // put on IO queue
                print_transfer(
                    current_job->id,
                    thread_data->thread_number, 
                    CPU, 
                    IO
                );
                job_queue_add(thread_data->io_queue, current_job);
            }
        }
    }
    return NULL;
}


void* io_thread(void* args){
    processor_thread_param_t* thread_data = (processor_thread_param_t*) args;
    while(processes_created == 0 || processes_created > processes_finished || submission_threads_finished < SUBMISSION_THREAD_COUNT){
        job* next_io_job = job_queue_remove(thread_data->io_queue);
        if (next_io_job != NULL){
            // emulated the processor running
            print_process_execution(
                next_io_job->id, 
                IO, 
                thread_data->thread_number
            );
            sleep_milliseconds(next_io_job->phase_type_and_duration[next_io_job->current_phase * 2 + 1]);

            // puts the job on the run queue or finish queue
            if(++next_io_job->current_phase == next_io_job->num_phases){ // checks if completed, then puts on finish queue
                next_io_job->completed = 1;
                print_transfer(
                    next_io_job->id,
                    thread_data->thread_number,
                    IO, 
                    Finish
                );
                job_queue_add(thread_data->finish_queue, next_io_job);
            } else {
                print_transfer(
                    next_io_job->id, 
                    thread_data->thread_number, 
                    IO, 
                    CPU
                );
                job_queue_add(thread_data->run_queue, next_io_job);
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

            int phase_number = ceil((double)rand() / RAND_MAX * MAX_PHASES_PER_PROCESS);
            job* new_job = calloc(1, sizeof(job));
            
            pthread_mutex_lock(&process_count_lock);
            *new_job = job_generate(processes_created, phase_number, thread_data->thread_number);
            processes_created++;
            pthread_mutex_unlock(&process_count_lock);

            printf("[%10.4lf] PID %d has been created and submitted to CPU queue\n", calculate_running_time(), new_job->id);
            job_queue_add(thread_data->run_queue, new_job);

            running_threads_submitted++;
            clock_gettime(CLOCK_MONOTONIC, &interval_start);
        } else { // Finishes jobs
            job* finished_process = job_queue_peek(thread_data->finish_queue);
            if (finished_process != NULL){ 
                if(finished_process->creator_thread_number == thread_data->thread_number){ // terminate job case
                    printf("[%10.4lf] PID %d has been completed\n", 
                        calculate_running_time(), 
                        finished_process->id
                    );
                    job_queue_remove(thread_data->finish_queue);
                    free(finished_process->phase_type_and_duration);
                    free(finished_process);

                    pthread_mutex_lock(&finished_process_count_lock);
                    processes_finished++;
                    pthread_mutex_unlock(&finished_process_count_lock);
                } // else do nothing
            }
        } // else do nothing

    }while((processes_created == 0 || processes_finished < processes_created) || running_threads_submitted < MAX_PROCESSES_CREATED);
    pthread_mutex_lock(&submission_threads_finished_lock);
    submission_threads_finished++;
    pthread_mutex_unlock(&submission_threads_finished_lock);
    return NULL;
}

void sleep_milliseconds(int millis){
    struct timespec ts = {
        .tv_sec = millis / 1000,
        .tv_nsec = (millis % 1000) * 1e6
    }, rem; 
    while(nanosleep(&ts, &rem) == -1 && errno == EINTR){
        ts = rem;
    }
}


double calculate_running_time(){ 
    struct timespec current_time;
    clock_gettime(CLOCK_MONOTONIC, &current_time);
    return (current_time.tv_sec - zero.tv_sec) + ((double)current_time.tv_nsec - (double)zero.tv_nsec) * 1e-9 ;
}

char* evaluate_processor_medium_type(queue_type_t theQueueType){
    switch (theQueueType) {
        case CPU:
        return "CPU";
        break;
        case IO:
        return "IO";
        break;
        case Finish:
        return "Finish";
        break;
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
        "[%10.4lf] PID %d has finished on %s handler %d and is being moved to the %s Queue\n", 
        calculate_running_time(), 
        thePID, 
        evaluate_processor_medium_type(theHandlerType),
        theThreadNumber, 
        evaluate_processor_medium_type(theDestinationType)
    );
}

void print_process_execution(int thePID, queue_type_t theHandlerType, int theThreadNumber){
    printf("[%10.4lf] PID %d is executing on %s handler %d \n",
        calculate_running_time(),
        thePID, 
        evaluate_processor_medium_type(theHandlerType), 
        theThreadNumber
    );
}
