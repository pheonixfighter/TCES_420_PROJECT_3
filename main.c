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


#define IO_THREAD_NUMBER 4
#define PROCESSOR_THREAD_NUMBER 8
#define ASSIGNMENT_THREAD_NUMBER 4


job_queue processor_queue;
job_queue IO_queue;
job_queue finish_queue;

int main(void){
   processor_queue = job_queue_init();
   IO_queue = job_queue_init();
   finish_queue = job_queue_init();

   




    
   return 0;
 }