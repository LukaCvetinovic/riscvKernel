//
// Created by os on 8/10/24.
//

#include "../h/TCB.hpp"

#include "../h/print.hpp"
#include "../h/syscall_c.hpp"


TCB* TCB::running=nullptr;
uint64 TCB::timeSliceCounter=0;
lista<TCB> TCB::uspavane;
lista<TCB> TCB::pauzirane;


void TCB::yield()
{
    thread_dispatch();
}

void TCB::dispatch()
{
    TCB* old = running;
    //printInteger2(Scheduler::br_niti());
    if(!old->isFinished()&&!old->uspavana && !old->pauzirana)
    {
        Scheduler::put(old);
    }
    running = Scheduler::get();
    TCB::contextSwitch(&old->context , &running->context);
}


TCB* TCB::createThread(Body body,void* arg)
{
    TCB* rez = new TCB(body,arg);
    Scheduler::put(rez);
    return rez;

}

TCB* TCB::createThread2(Body body, void* arg)
{
    TCB* rez = new TCB(body,arg);
    return rez;
}


TCB* TCB::createThread(Body body, void* arg, void* stack)
{
    TCB* rez = new TCB(body,arg,stack);
    Scheduler::put(rez);
    return rez;
}


int TCB::sleep(time_t v)
{
    uspavane.Dodaj(TCB::running,v);
    running->uspavana=true;
    //todo vrati thread_dispatch()
    TCB::dispatch();
    return 0;
}

void TCB::pauziraj(time_t v)
{
    if(v==0)
    {
        isteklo = true;
    }else
    {
        pauzirane.Dodaj(this,v);
    }
}

