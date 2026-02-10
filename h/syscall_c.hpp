//
// Created by os on 8/9/24.
//

#ifndef SISTEMSKIPOZIVC_HPP
#define SISTEMSKIPOZIVC_HPP

#include "TCB.hpp"
#include "../lib/hw.h"
#include "../h/Semaphore.hpp"


typedef TCB _thread;

void* mem_alloc(size_t size);
int mem_free(void* ptr);

void thread_dispatch();

int thread_exit();


typedef _thread* thread_t;

int thread_create (thread_t* handle,void(*start_routine)(void*),void* arg);

typedef sem _sem;

typedef _sem* sem_t;


int sem_open(sem_t* handle , unsigned init);

int sem_close(sem_t handle);

int sem_wait(sem_t id);

int sem_signal(sem_t id);

int sem_trywait(sem_t id);

int sem_timedwait(sem_t id,time_t timeout);

void putc(char key);

char getc();

typedef unsigned long time_t;
int time_sleep (time_t);



#endif //SISTEMSKIPOZIVC_HPP
