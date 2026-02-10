//
// Created by os on 8/11/24.
//

#include "../h/Scheduler.hpp"

Queue<TCB> Scheduler::RedSpremnih;

TCB* Scheduler::get()
{
    return RedSpremnih.DohvPoc();
}

void Scheduler::put(TCB* t)
{
    RedSpremnih.DodajNaKraj(t);
}

int Scheduler::br_niti()
{
    return RedSpremnih.br();
}


