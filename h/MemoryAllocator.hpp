//
// Created by os on 8/6/24.
//

#ifndef MEMORYALLOCATOR_HPP
#define MEMORYALLOCATOR_HPP

#include "../lib/hw.h"

class MemoryAllocator {
    private:

        static int *mem;
        static int n;
        static void init();
        static void *start_addr;
        static bool inic;

    public:
        static void* mem_alloc(size_t size);
        static int mem_free(void* pok);
        static void test();


};



#endif //MEMORYALLOCATOR_HPP
