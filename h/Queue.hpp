//
// Created by os on 8/11/24.
//

#ifndef QUEUE_HPP
#define QUEUE_HPP

#include "MemoryAllocator.hpp"

template <typename T>
class Queue {

private:
    struct elem
    {
        T* pod;
        elem* next;

        elem(T* pod,elem* next):pod(pod),next(next){}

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
    };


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


    elem* poc;
    elem* kraj;

public:
    Queue():poc(nullptr),kraj(nullptr){}

    void DodajNaKraj(T* pod)
    {
        elem* novi = new elem(pod,nullptr);
        if(kraj==nullptr)
        {
            poc=novi;
            kraj=novi;
        }else
        {
            kraj->next=novi;
            kraj=novi;
        }
    }

    T* DohvPoc()
    {
        if(poc==nullptr)return nullptr;
        T* rez = poc->pod;
        elem* old = poc;
        if(poc == kraj)
        {
            poc = nullptr;
            kraj=nullptr;
        }else
        {
            poc = poc->next;
        }
        delete old;
        return rez;
    }

    T* pogledajPrvog()
    {
        if(poc == nullptr)return nullptr;
        return poc->pod;
    }

    int br()
    {
        elem* p = poc;
        int a = 0;
        while (p)
        {
            a++;
            p=p->next;
        }
        return a;
    }
};



#endif //QUEUE_HPP
