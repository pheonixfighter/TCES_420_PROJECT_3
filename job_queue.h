/**
 * @file job_queue.h
 * @author Robert Cromer
 * @brief Contains the prototypes for a job queue type and the functions to manage it
 * @version 0.1
 * @date 2026-11-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */


#include "job.h"
#include <pthread.h>

#ifndef JOB_QUEUE
#define JOB_QUEUE


#define QUEUE_BASE_BACKING_SIZE 10



/**
 * @brief A type representing the various queues that will exist. 
 * 
 */
typedef struct{
    unsigned int size;
    unsigned int backing_size;
    job **data;
    pthread_mutex_t lock;
} job_queue;

/**
 * @brief Creates an empty job queue
 * 
 * @return job_queue An empty job queue
 */
job_queue job_queue_init();


/**
 * @brief Adds a new job to a selected queue
 * 
 * @param theQueue The queue to add the job to
 * @param theJob The job that will be added to the queue
 */
void job_queue_add(job_queue*, job*);

/**
 * @brief Removes and returns an element from the queue
 * 
 * @param theQueue The queues to be from removed from
 * @return job The job removed from teh queue
 */
job* job_queue_remove(job_queue*);

/**
 * @brief 
 *
 * @param theQueue the queue being investigated
 * @return job* the job at the front of the queue
 */
job* job_queue_peek(job_queue*);

/**
 * @brief Returns the size of a job queue
 * 
 * @param theQueue the queue being checked for size
 * @return int 
 */
int job_queue_size(job_queue*);

#endif