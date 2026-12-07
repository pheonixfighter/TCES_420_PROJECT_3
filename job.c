/**
 * @file job.c
 * @author Robert Cromer
 * @brief Contains implementation code for the job-related functions
 * @version 0.1
 * @date 2026-11-28
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "job.h"
#include <stdlib.h>
#include <math.h>


/**
* @brief How many pieces of data are stored per phase in a job
* 
*/
#define NUMBER_VALUES_PER_PHASE 2
#define MAX_PHASE_DURATION_MILLIS 20

/**
 * @brief generates a job with random time intervals for each phase. 
 * 
 * @param theID the process ID to assign the job
 * @param theNumPhases How many phases the job will have
 * @param creator_thread The thread that created the job
 * @return job 
 */
job job_generate(int theID, int theNumPhases, int creator_thread){

    job new_job;
    new_job.id = theID;
    new_job.num_phases = theNumPhases;
    new_job.completed = 0;
    new_job.current_phase = 0;
    new_job.creator_thread_number = creator_thread;


    // creates 1-d collection of 2-element arrays where the first index contains the type of phase and the second 
    // index contains the duration of the phase in milliseconds
    int* new_type_and_duration = calloc(NUMBER_VALUES_PER_PHASE * theNumPhases, sizeof(int));
    for(int i = 0; i < theNumPhases; i++){
        new_type_and_duration[2 * i] = i % 2;
        new_type_and_duration[2 * i + 1] = ceil(((double)rand() / RAND_MAX) * MAX_PHASE_DURATION_MILLIS);
    }

    new_job.phase_type_and_duration = new_type_and_duration;

    return new_job;
}