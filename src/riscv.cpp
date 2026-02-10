//
// Created by os on 8/7/24.
//

#include "../h/MemoryAllocator.hpp"
#include "../h/riscv.hpp"


#include "../h/TCB.hpp"

#include "../h/print.hpp"
#include "../h/syscall_c.hpp"

#include "../h/Semaphore.hpp"
#include "../lib/console.h"
#include "../test/printing.hpp"

void riscv::IspitajPrekid()
{
    uint64 scause = r_scause();


    if(scause == 0x0000000000000008 || scause == 0x0000000000000009)
    {
        uint64 sstatus = r_sstatus();;
        uint64 sepc = r_sepc()+4;
        //procitaj kod poziva iz a0
        uint64 volatile a0;
        __asm__ volatile("mv %[a0] , a0" : [a0] "=r"(a0));
        void* rez;
        void* ptr;
        int rez2 ;
        char c;
        TCB** nova_nit;
        void (*start_routine)(void*);
        void* arg;
        void* stack;
        time_t vreme;

        sem** handle;
        unsigned init;
        sem* semafor;
        switch (a0)
        {
            //mem_alloc
        case 0x01:
            size_t size;
            __asm__ volatile("mv %0,a1" :"=r"(size));
            rez = MemoryAllocator::mem_alloc(size);
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez));
            break;
            //mem_free
        case 0x02:
            __asm__ volatile("mv %0,a1":"=r"(ptr));
            rez2 = MemoryAllocator::mem_free(ptr);
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;
            //dispatch
        case 0x13:
            TCB::timeSliceCounter=0;
            TCB::dispatch();
            break;
            //exit
        case 0x12:
            TCB::running->setFinished(true);
            //TCB::timeSliceCounter=0;
           // printString2("aaa");
            TCB::dispatch();
            rez2 = 0;
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;
        case 0x11:

            __asm__ volatile("mv %0, a1" : "=r"(nova_nit));
            __asm__ volatile("mv %0, a2" : "=r"(start_routine));
            __asm__ volatile("mv %0, a3" : "=r"(arg));
            __asm__ volatile("mv %0, a7" : "=r"(stack));
            *nova_nit=TCB::createThread(start_routine,arg,stack);

            if(*nova_nit!=nullptr)//uspela alokacija
            {
               rez2 = 0;
            }else//nije usoela alokacija
            {
                rez2 = -1;
            }
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));

            break;

        case 0x21:
          //  printString2("open");
            __asm__ volatile("mv %0, a1" : "=r"(handle));
            __asm__ volatile("mv %0, a2" : "=r"(init));

            *handle = sem::open(init);

            if(*handle!=nullptr)//uspela alokacija
            {
                rez2 = 0;
            }else//nije usoela alokacija
            {
               rez2=-1;
            }
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;

        case 0x22:
            __asm__ volatile("mv %0, a1" : "=r"(semafor));
            if(semafor!=nullptr)
            {
                rez2 = semafor->close();
            }else
            {
                rez2=-2;
            }

            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;

        case 0x23:
            __asm__ volatile("mv %0, a1" : "=r"(semafor));


            if(semafor!=nullptr)
            {
                rez2 = semafor->wait();
            }else
            {
                rez2=-2;
            }

            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;

        case 0x24:
            __asm__ volatile("mv %0, a1" : "=r"(semafor));
            if(semafor!=nullptr)
            {
                rez2 = semafor->signal();
            }else
            {
                rez2=-2;
            }
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;

            //timedWait
        case 0x25:
            __asm__ volatile("mv %0, a1" : "=r"(semafor));
            __asm__ volatile("mv %0, a2" : "=r"(vreme));

            rez2=semafor->timedWait(vreme);


            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));

            break;
        case 0x26:
            __asm__ volatile("mv %0, a1" : "=r"(semafor));
            rez2=semafor->tryWait();
            /*__asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));*/
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;

        //time_sleep
        case 0x31:
            __asm__ volatile("mv %0, a1" : "=r"(vreme));
            TCB::timeSliceCounter=0;
            rez2=TCB::sleep(vreme);
            /*__asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));*/
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(rez2));
            break;

        case 0x41:
            c=__getc();
            __asm__ volatile("mv a0, %[a0]" : : [a0] "r"(c));
            break;

        case 0x42:
            __asm__ volatile("mv %0, a1" : "=r"(c));
            //console::putcConsole(c);
            __putc(c);
            break;

        default:
            w_sstatus(sstatus);
            mc_sstatus(Status_SPP);
            w_sepc(sepc);
            return;
            break;
        }

        w_sepc(sepc);
        w_sstatus(sstatus);
    }else if(scause == 0x8000000000000001)
    {//timer
        /*TCB::pauzirane.smanjiVreme();
        TCB::uspavane.smanjiVreme();

        //update uspavanih niti
        while(TCB::uspavane.VremePrvog()==0)
        {
            TCB* a = TCB::uspavane.DohvPoc();
            a->setUspavane(false);
            if(!a->isFinished()&&!a->isPaused())
            {
                Scheduler::put(a);
            }
        }

        while(TCB::pauzirane.VremePrvog()<=0)
        {
            TCB* a = TCB::pauzirane.DohvPoc();
            a->setIsteklo(true);
        }*/

        /*TCB::timeSliceCounter++;
        if(TCB::timeSliceCounter>=TCB::running->timeSlice && Scheduler::br_niti()!=0)
        {
            //printString("bbbbbbbbbbbbbbbbbbbbbbbbbbb");
            uint64 sepc2 = r_sepc();
            uint64 sstatus2 = r_sstatus();
            TCB::timeSliceCounter=0;
            //todo vrati thread_dispatch()
            TCB::dispatch();
            w_sstatus(sstatus2);
            w_sepc(sepc2);
        }*/

        mc_sip(SIP_SSIE);

    }else if(scause == 0x8000000000000009)
    {
        //KONZOLA
       // int a = plic_claim();

        /*
        if(a==CONSOLE_IRQ)
        {

            if ((*((char *) CONSOLE_STATUS) & CONSOLE_RX_STATUS_BIT)) {
                char c = *(char *) CONSOLE_RX_DATA;
                console::ConsoleInputHandler(c);
            }
            plic_complete(CONSOLE_IRQ);
        }
        w_sstatus(sstatus);
        w_sepc(sepc3);*/
        console_handler();

    }else
    {
        printString2("ERROR! SCAUSE:");
        printInteger2(scause);
        printString2("\n");
        printInteger2(r_stval());
    }



}

void riscv::popSppSpie()
{
    __asm__ volatile("csrw sepc,ra");
    __asm__ volatile("sret");
}


