//
// Created by os on 8/11/24.
//

#ifndef SCHEDULER_HPP
#define SCHEDULER_HPP

#include "Queue.hpp"

class TCB;


class Scheduler {
private:
    static Queue<TCB> RedSpremnih;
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

public:
    static void put(TCB *t);
    static TCB* get();
    static int br_niti();
};



#endif //SCHEDULER_HPP
