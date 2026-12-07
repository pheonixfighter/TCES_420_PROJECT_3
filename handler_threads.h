/**
 * @file handler_threads.h
 * @author Robert Cromer
 * @brief The header file for the handler threads representing cores in the main file
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "job_queue.h"
#include <time.h>


#ifndef HANDLER_THREADS_H
#define HANDLER_THREADS_H

#define TOTAL_THREAD_COUNT 16
#define IO_THREAD_COUNT 4
#define PROCESSOR_THREAD_COUNT 8
#define SUBMISSION_THREAD_COUNT 4

extern struct timespec zero;

/**
 * @brief The parameter for the the run_thread 
 * 
 */
typedef struct{
    job_queue* run_queue;
    job_queue* io_queue;
    job_queue* finish_queue;
    int thread_number;
}processor_thread_param_t;


void* run_thread(void*);
void* io_thread(void*);
void* submission_thread(void*);

#endif