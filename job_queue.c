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
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>


job_queue job_queue_init(){
    job_queue new_queue;
    new_queue.size = 0;
    new_queue.backing_size = QUEUE_BASE_BACKING_SIZE;
    new_queue.data = calloc(QUEUE_BASE_BACKING_SIZE, sizeof(*new_queue.data));
    pthread_mutex_init(&new_queue.lock, NULL);
    return new_queue;
}

void job_queue_add(job_queue* theQueue, job * theJob){
    pthread_mutex_lock(&theQueue->lock);
    // checks for the backing array being full
    if(theQueue->backing_size == theQueue->size){
        printf(" EXPANDING CURRENT SIZE: %d", theQueue->size);
        job **new_data = calloc(theQueue->backing_size * 2, sizeof(job*));
        theQueue->backing_size *= 2;
        for(int i = 0; i < theQueue->size; i++){
            new_data[i] = theQueue->data[i];
        }
        free(theQueue->data);
        theQueue->data = new_data;
    }

    // Adds an element to the queue
    theQueue->data[theQueue->size] = theJob;
    theQueue->size++;
    pthread_mutex_unlock(&theQueue->lock);
}

job* job_queue_remove(job_queue* theQueue){
    pthread_mutex_lock(&theQueue->lock);
    if(theQueue->size == 0){
        pthread_mutex_unlock(&theQueue->lock);
        return NULL;
    } else{
        job* firstJob = theQueue->data[0];
        // Implementing shift because there is not enough time to implement a circular queue
        // Not nulling the tail pointer in the queue for efficiency
        for(int i = 0; i < theQueue->size - 1; i++){
            theQueue->data[i] = theQueue->data[i + 1];
        }
        theQueue->size--;
        pthread_mutex_unlock(&theQueue->lock);
        return firstJob;
    }
}

// TODO: Add a peek function
job* job_queue_peek(job_queue* theQueue){
    if(theQueue->size == 0){
        return NULL;
    } else {
        return theQueue->data[0];
    }
}

int job_queue_size(job_queue* theQueue){
    return theQueue->size;
}