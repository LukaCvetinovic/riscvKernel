//
// Created by os on 8/10/24.
//

#ifndef TCB_HPP
#define TCB_HPP

#include "../lib/hw.h"
#include "Scheduler.hpp"
#include "riscv.hpp"
#include "lista.hpp"

class TCB {
public:

    void* operator new(uint64 n){
        return MemoryAllocator::mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    }
    void* operator new[](uint64 n){
        return MemoryAllocator::mem_alloc((n+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    }
    void operator delete(void* p) noexcept{
        MemoryAllocator::mem_free(p);
    }
    void operator delete[](void* p) noexcept{
        MemoryAllocator::mem_free(p);
    }

    friend class riscv;

    uint64 gettimeSlice()const{return timeSlice;}

    friend class sem;

    using Body = void(*)(void *);


    bool isFinished() const{return finished;}
    bool isPaused() const{return pauzirana;}
    bool isIsteklo() const{return isteklo;}

    void setPaused(bool pauz){pauzirana=pauz;}
    void setUspavane(bool usp){uspavana=usp;}
    void setIsteklo(bool ist){isteklo=ist;}



    void setFinished(bool finished){TCB::finished=finished;}


    static TCB* createThread(Body body , void* arg);
    static  TCB* createThread2(Body body,void* arg);
    static TCB* createThread(Body body, void* arg , void* stack);


    static void yield();
    static TCB* running;

    static void dispatch();
    static int sleep(time_t v);

    void pauziraj(time_t v);


private:

    TCB(Body body,void * arg2):
        body(body),
        arg(arg2),
        stack(new uint64[DEFAULT_STACK_SIZE]),
        context({(uint64)&threadWraper,(uint64)&stack[DEFAULT_STACK_SIZE-1]}),
        timeSlice(DEFAULT_TIME_SLICE),
        finished(false),
        pauzirana(false),
        uspavana(false),
        isteklo(false)
    {
        //Scheduler::put(this);
    }



    TCB(Body body,void *arg2 , void* stack2):
        body(body),
        arg(arg2),
        stack((uint64*)((uint8*)stack2 - DEFAULT_STACK_SIZE + sizeof(uint64))),
        context({(uint64)&threadWraper,(uint64)stack2}),
        timeSlice(DEFAULT_TIME_SLICE),
        finished(false),
        pauzirana(false),
        uspavana(false),
        isteklo(false)
    {
        //Scheduler::put(this);
    }


    struct Context
    {
        uint64 ra;
        uint64 sp;
    };
    Body body;
    void* arg;

    uint64 *stack;
    Context context;
    uint64 timeSlice;
    bool finished;
    bool pauzirana;
    bool uspavana;
    bool isteklo;

    static uint64 timeSliceCounter;
    static lista<TCB> uspavane;
    static lista<TCB> pauzirane;

    static void contextSwitch(Context *old , Context *running);

    static void threadWraper()
    {
        riscv::popSppSpie();
        running->body(running->arg);
        running->setFinished(true);
        TCB::yield();
    }




};



#endif //TCB_HPP
