//
// Created by os on 8/13/24.
//

#include "../h/syscall_cpp.hpp"


#include "../test/printing.hpp"


void* operator new(size_t size){
    return mem_alloc(size);
    //return MemoryAllocator::mem_alloc(size);
}

void* operator new[](size_t size){
    return mem_alloc(size);
}

void operator delete(void* ptr){
    mem_free(ptr);
}


void operator delete[](void* ptr){
    mem_free(ptr);
}


Thread::Thread()
{
    body = runWraper;
    arg = this;
    myHandle=nullptr;
}

Thread::~Thread()
{
    if(myHandle->isFinished())
    {
        delete myHandle;
    }
}

int Thread::start()
{
    int rez=thread_create(&myHandle,body,arg);
    return rez;
}

void Thread::dispatch()
{
    thread_dispatch();
}

int Thread::sleep(time_t a)
{
    return time_sleep(a);
}

void Thread::runWraper(void* t)
{

    Thread* nit = (Thread*)t;
    nit->run();
}

Semaphore::Semaphore(unsigned init)
{
    sem_open(&myHandle,init);
}

Semaphore::~Semaphore()
{
    if(myHandle->colsed())
    {
        delete myHandle;
    }
}


int Semaphore::wait()
{
    return sem_wait(myHandle);
}


int Semaphore::signal()
{
    return sem_signal(myHandle);
}

int Semaphore::timedWait(time_t a)
{
    return sem_timedwait(myHandle,a);
}

int Semaphore::tryWait()
{
    return sem_trywait(myHandle);
}


char Console::getc()
{
    return SISTEMSKIPOZIVC_HPP::getc();
}

void Console::putc(char a)
{
    SISTEMSKIPOZIVC_HPP::putc(a);
}










