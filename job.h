




#ifndef JOB
#define JOB 

/**
 * @brief A typedef representing the process being onboarded to the CPU
 * 
 */
typedef struct{
    unsigned int id, num_phases, current_phase;
    int *phase_type_and_duration;
    int completed;
} job;

job initialize_job(int, int, int*);




#endif