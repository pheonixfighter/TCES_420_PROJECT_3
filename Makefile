main.out: main.o handler_threads.o job_queue.o job.o
	gcc main.o handler_threads.o job.o job_queue.o -o main.out -pthread  -lm

main.o: main.c job_queue.h handler_threads.h
	gcc -c main.c job_queue.h handler_threads.h

handler_threads.o: handler_threads.c job_queue.h job.h
	gcc -c handler_threads.c job_queue.h job.h -lm

job_queue.o: job_queue.c job.h
	gcc -c job_queue.c job.h 

job.o: job.c
	gcc -c job.c

