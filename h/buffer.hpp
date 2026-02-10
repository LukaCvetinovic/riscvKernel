//
// Created by os on 8/26/24.
//

#ifndef BUFFER_HPP
#define BUFFER_HPP

#include "Semaphore.hpp"

const int BUFFSIZE = 10000;

class buffer {
private:
    char buff[BUFFSIZE];
    int head,tail;
    sem* space_available;
    sem* item_available;
    sem* mutex;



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
    buffer();
    void bbuf_close();
    void bbuf_put(char c);
    char bbuf_get();
    char bbuf_get2();


};



#endif //BUFFER_HPP
