//
// Created by marko on 20.4.22..
//



#include "../h/TCB.hpp"
#include "../h/beskonacna.hpp"
#include "../h/console.hpp"
#include "../h/riscv.hpp"
#include "../h/syscall_cpp.hpp"
#include "../test/printing.hpp"


extern void userMain();
void userMainWrapper(void*){
    userMain();
}


void main() {
    //postavljanje trapHandlera
    riscv::w_stvec((uint64)((&riscv::PrekidnaRutina)));

    //TCB za main
    TCB *thread0 = TCB::createThread2(nullptr,nullptr);
    TCB::running = thread0;

    //omogucavanje prekida i promena rezima na korisnicki
    riscv::ms_sstatus(riscv::SIP_SSIE);
    __asm__ volatile("li a0,0x00");
    __asm__ volatile("ecall");



    /*Thread* a;
    a = new Thread(test, nullptr);
    a->start();*/
    //int i =0;

    /*TCB *thread1 = TCB::createThread(userMainWrapper,nullptr);
    while(!thread1->isFinished())
    {
        thread_dispatch();
    }*/


    userMain();

}