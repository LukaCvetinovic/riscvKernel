//
// Created by os on 8/17/24.
//

#ifndef SEMAPHORE_HPP
#define SEMAPHORE_HPP


#include "Queue.hpp"
#include "TCB.hpp"

class sem {

public:
    static sem* open(int cnt);

    int wait();
    int signal();

    int timedWait(time_t vreme);

    int close();

    bool colsed()
    {
        return isClosed;

    }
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

    int tryWait()
    {
        if(isClosed){return -1;}
        if(cnt<=0)
        {
            return 0;
        }else
        {
            return 1;
        }
    }
    sem(int cnt = 1):cnt(cnt),isClosed(false){}
private:


    int cnt;
    bool isClosed;

    Queue<TCB> BlockedQueue;
};



#endif //SEMAPHORE_HPP