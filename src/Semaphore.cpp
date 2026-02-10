//
// Created by os on 8/17/24.
//

#include "../h/Semaphore.hpp"

#include "../h/syscall_c.hpp"

sem* sem::open(int cnt)
{
    return new sem(cnt);
}


int sem::wait()
{
    if(isClosed)return -1;
    if(--cnt<0)
    {
        TCB* old = TCB::running;
        BlockedQueue.DodajNaKraj(old);
        old->setPaused(true);
        TCB::running = Scheduler::get();
        TCB::contextSwitch(&old->context , &TCB::running->context);
        //TCB::dispatch();

    }
    return 0;
}

int sem::timedWait(time_t vreme)
{
    if(isClosed)return -1;
    if(--cnt<0)
    {
        TCB* old = TCB::running;
        BlockedQueue.DodajNaKraj(old);
        old->setPaused(true);
        old->setIsteklo(false);

        old->pauziraj(vreme);
//todo vrati thread_dispatch()
        TCB::dispatch();


        // Vraćamo kontrolu nakon što je nit oslobođena iz čekanja
        if (isClosed) return -1;


        if (TCB::running->isIsteklo()) {
            TCB::running->setIsteklo(false);
            return -2;
        } else {
            return 0; // Uspeh
        }
    }else
    {

        return 0;
    }
}


int sem::signal()
{

    if(isClosed)return -1;

    if(++cnt<=0)
    {
        TCB* a=BlockedQueue.DohvPoc();
        a->setPaused(false);
        if(!a->isIsteklo())
        {
            TCB::pauzirane.Izbaci(a);
        }
        Scheduler::put(a);
    }
    return 0;
}


int sem::close()
{
    if(isClosed)
    {
        return -1;
    }
    isClosed = true;

    while(BlockedQueue.pogledajPrvog()!=nullptr)
    {
        Scheduler::put(BlockedQueue.DohvPoc());
    }
    return 0;
}