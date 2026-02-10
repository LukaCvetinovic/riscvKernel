//
// Created by os on 8/9/24.
//

#include "../h/syscall_c.hpp"

#include "../lib/hw.h"

void* mem_alloc(size_t size)
{
    size_t size2 = (size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE;

    //zaokruziti size_t na bolokove
    __asm__ volatile("mv a1, %0" : : "r"(size2));
    __asm__ volatile("li a0,0x01");

    __asm__ volatile("ecall");

    void* rez;
    __asm__ volatile("mv %0,a0" :"=r"(rez));
    return rez;
}

int mem_free(void* ptr)
{

    __asm__ volatile("mv a1,%0" : :"r"(ptr));
    __asm__ volatile("li a0,0x02");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;
}

void thread_dispatch()
{
    __asm__ volatile("li a0,0x13");

    __asm__ volatile("ecall");

}

int exit()
{
    __asm__ volatile("li a0,0x12");

    __asm__ volatile("ecall");
    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;
}

int thread_create(thread_t* handle, void (*start_routine)(void*), void* arg)
{

    //alociraj stek
    uint64* stack_start = new uint64[DEFAULT_STACK_SIZE];
    void* stack = (void*)(&stack_start[DEFAULT_STACK_SIZE-1]);


    __asm__ volatile("mv a7,%0": :"r"(stack));

    __asm__ volatile("mv a3,%0": :"r"(arg));

    __asm__ volatile("mv a2,%0": :"r"(start_routine));

    __asm__ volatile("mv a1,%0": :"r"(handle));

    __asm__ volatile("li a0 , 0x11");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;

}

int sem_open(sem_t* handle, unsigned init)
{
    __asm__ volatile("mv a2,%0": :"r"(init));

    __asm__ volatile("mv a1,%0": :"r"(handle));

    __asm__ volatile("li a0 , 0x21");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;

}

int sem_close(sem_t handle)
{
    __asm__ volatile("mv a1,%0": :"r"(handle));

    __asm__ volatile("li a0 , 0x22");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;
}


int sem_wait(sem_t id)
{
    __asm__ volatile("mv a1,%0": :"r"(id));

    __asm__ volatile("li a0 , 0x23");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;
}

int sem_signal(sem_t id)
{

    __asm__ volatile("mv a1,%0": :"r"(id));

    __asm__ volatile("li a0 , 0x24");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;
}


int sem_trywait(sem_t id)
{
    __asm__ volatile("mv a1,%0": :"r"(id));

    __asm__ volatile("li a0 , 0x26");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;

}

int sem_timedwait(sem_t id, time_t timeout)
{
    __asm__ volatile("mv a2,%0": :"r"(timeout));

    __asm__ volatile("mv a1,%0": :"r"(id));

    __asm__ volatile("li a0 , 0x25");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;

}



char getc()
{
    __asm__ volatile("li a0 , 0x41");

    __asm__ volatile("ecall");

    char rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return rez;

}

void putc(char key)
{
    __asm__ volatile("mv a1,%0": :"r"(key));

    __asm__ volatile("li a0 , 0x42");

    __asm__ volatile("ecall");
}

int time_sleep(time_t vreme)
{
    __asm__ volatile("mv a1,%0": :"r"(vreme));

    __asm__ volatile("li a0 , 0x31");

    __asm__ volatile("ecall");

    int rez;
    __asm__ volatile("mv %0,a0":"=r"(rez));
    return 0;

}
