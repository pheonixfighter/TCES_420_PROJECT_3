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


#ifndef JOB_H
#define JOB_H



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

/**
 * @brief generates a job with random time intervals for each phase. 
 * 
 * @param theID the process ID to assign the job
 * @param theNumPhases How many phases the job will have
 * @param creator_thread The thread that created the job
 * @return job 
 */
job job_generate(int, int, int);




#endif