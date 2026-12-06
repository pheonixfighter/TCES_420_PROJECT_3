/**
 * @file main.c
 * @author Robert Cromer
 * @brief Contains the executable code for Project 3
 * @version 0.1
 * @date 2026-11-30
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "job_queue.h"
#include "handler_threads.h"
#include <pthread.h>
#include <stdlib.h>

#define TOTAL_THREAD_COUNT 16
#define IO_THREAD_COUNT 4
#define PROCESSOR_THREAD_COUNT 8
#define ASSIGNMENT_THREAD_COUNT 4


job_queue processor_queue;
job_queue IO_queue;
job_queue finish_queue;

int main(void){
  srand(time(NULL));
  
  job_queue io_queue = job_queue_init();
  job_queue processor_queue = job_queue_init();
  job_queue finish_queue = job_queue_init();

  pthread_t threads[TOTAL_THREAD_COUNT];
  processor_thread_param_t thread_inputs[TOTAL_THREAD_COUNT];


  // Initializes submission threads
  for(int i = 0; i < ASSIGNMENT_THREAD_COUNT; i++){
    thread_inputs[i].thread_number = i;
    thread_inputs[i].finish_queue = &finish_queue;
    thread_inputs[i].io_queue = &io_queue;
    thread_inputs[i].run_queue = &processor_queue;

    pthread_create(
      &threads[i], 
      NULL, 
      &submission_thread, 
      (void*)&thread_inputs[i]
    );
  }

  // Starts processor threads
  for(int i = ASSIGNMENT_THREAD_COUNT; i < ASSIGNMENT_THREAD_COUNT + PROCESSOR_THREAD_COUNT; i++){
    thread_inputs[i].thread_number = i;
    thread_inputs[i].finish_queue = &finish_queue;
    thread_inputs[i].io_queue = &io_queue;
    thread_inputs[i].run_queue = &processor_queue;

    pthread_create(
      &threads[i], 
      NULL, 
      &run_thread,
      (void*)&thread_inputs[i]
    );
  }

  // Starts IO threads
  for(int i = ASSIGNMENT_THREAD_COUNT + PROCESSOR_THREAD_COUNT; i < TOTAL_THREAD_COUNT; i++){
    thread_inputs[i].thread_number = i;
    thread_inputs[i].finish_queue = &finish_queue;
    thread_inputs[i].io_queue = &io_queue;
    thread_inputs[i].run_queue = &processor_queue;

    pthread_create(
      &threads[i], 
      NULL, 
      &io_thread,
      (void*)&thread_inputs[i]
    );
  }

  // Finishes program
  for(int i = 0; i < TOTAL_THREAD_COUNT; i++){
    pthread_join(threads[i], NULL);
  }

}