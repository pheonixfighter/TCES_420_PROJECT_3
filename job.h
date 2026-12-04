/**
 * @file job.h
 * @author Robert Cromer
 * @brief Contains functions for the jobs
 * @version 0.1
 * @date 2026-11-30
 * 
 * @copyright Copyright (c) 2026
 * 
 */


#ifndef JOB
#define JOB 


#define JOB_MAX_PHASE_DURATION_MILLIS 20

/**
 * @brief A typedef representing the process being onboarded to the CPU
 * 
 */
typedef struct{
    unsigned int id, num_phases, current_phase;
    int *phase_type_and_duration;
    int completed;
    int creator_thread_number;
} job;

job job_generate(int, int, int);




#endif