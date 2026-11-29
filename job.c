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

/**
* @brief How many pieces of data are stored per phase in a job
* 
*/
#define NUMBER_VALUES_PER_PHASE 2

job job_initialize(int theId, int theNumPhases, int * thePhaseData){
    job new_job;
    new_job.id = theId;
    new_job.num_phases = theNumPhases;
    new_job.phase_type_and_duration = thePhaseData;
    new_job.current_phase = 0; // Current phase initialized to 0, and will be modified when the phase is complete on the CPU thread
    return new_job;
}