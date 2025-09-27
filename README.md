AGH UST Course of System Programming 
================================================
This repository contains the materials for the course of System Programming at the AGH University of Science and Technology.
Exercises solved during the course.

## Labs overview

- lab1: Basics, simple C program and Makefile (countdown with sleep).
- lab2: Libraries and linking — build and use static (.a) and shared (.so) libraries; runtime dynamic loading with dlopen/dlsym (Collatz example).
- lab3: Files and directories — recursively traverse folders and process .txt files; reverse lines and mirror output tree (DIR/readdir/stat, fopen/fwrite).
- lab4: Processes — fork, wait, exec; demonstrate parent/child PIDs, variable scope, and replacing process image with execl.
- lab5: Signals — set dispositions (default/ignore/custom), mask and check pending signals; sender/catcher using sigqueue with SA_SIGINFO and Ctrl+C handling.
- lab6: IPC with pipes — unnamed pipes and multiple processes to integrate a function; named pipes (FIFOs) for request/response between processes.
- lab7: POSIX message queues — simple chat-style server/client with registration (INIT) and broadcasting via mq_open/mq_send/mq_receive.
- lab8: Shared memory and semaphores — producer/consumer with a circular buffer using shm_open/mmap and named semaphores to synchronize printers and clients.
- lab9: Threads — pthreads-based parallel numeric integration; join and aggregate partial results, basic timing.
- lab10: Thread synchronization — mutexes and condition variables to coordinate doctor/patients and pharmacists (bounded buffer-style logic).
- lab11: UDP sockets — multi-client datagram chat using recvfrom/sendto, epoll for readiness, and periodic PING/ALIVE keepalive.
- lab12: TCP sockets — multi-client server with epoll; client registration by name, commands (LIST, 2ALL, 2ONE, STOP), and PING/ALIVE keepalive.
