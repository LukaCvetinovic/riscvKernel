//
// Created by os on 8/11/24.
//

#ifndef LISTA_HPP
#define LISTA_HPP


#include "../lib/hw.h"
#include "MemoryAllocator.hpp"
#include "print.hpp"
template <typename T>
class lista {
private:
    struct elem
    {
        T* pod;
        elem* next;
        time_t vreme;
        elem(T* pod , elem* next,time_t vreme):pod(pod),next(next),vreme(vreme){}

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
    elem* poc;
    elem* kraj;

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
    lista():poc(nullptr),kraj(nullptr){}



    int br_elem()
    {
        if(poc==nullptr)return 0;

        elem* p = poc;
        int s = 0;
        while(p)
        {
            s++;
            p=p->next;
        }
        return s;
    }

    void Izbaci(T* data)
    {
        elem* p = poc;
        elem* q = nullptr;
        while(p!=nullptr)
        {
            if(p->pod==data)
            {
                break;
            }
            q=p;
            p=p->next;
        }
        if(p!=nullptr)
        {
            if(q==nullptr)
            {
                poc = poc->next;
                if(poc==nullptr)kraj=nullptr;
                delete p;
            }else{
                q->next=p->next;
                p->next=nullptr;
                if(p==kraj)kraj=q;
                delete p;
            }
        }
    }

    void Dodaj(T* data,time_t v)
    {

        elem* novi =new elem(data,nullptr,v);
        if(poc==nullptr)
        {
            poc = novi;
            kraj=novi;
        }else{
            elem* p = poc;
            if(p->vreme>v)
            {
                novi->next=p;
                while(p)
                {
                    p->vreme=p->vreme-v;
                    p=p->next;
                }
                poc = novi;
            }else
            {
                elem* p2=p;
                while(p && p->vreme<=novi->vreme)
                {
                    novi->vreme=novi->vreme-p->vreme;
                    //if(p->next->vreme>novi->vreme)break;
                    p2=p;
                    p=p->next;
                }
                novi->next=p;
                p2->next=novi;
                if(p2==kraj)kraj=novi;

            }
        }
    }

    time_t VremePrvog()
    {

        if(poc)
        {

            return poc->vreme;
        }
        return -1;
    }

    void smanjiVreme()
    {

        if(poc)poc->vreme=poc->vreme-1;
    }

    void DodajNaKraj(T* data)
    {

        elem* novi = new elem(data,nullptr);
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
        elem* s = poc;
        if(poc == kraj)
        {
            poc = nullptr;
            kraj=nullptr;
        }else
        {

            poc = poc->next;
        }
        delete s;
        return rez;
    }

    T* pogldajPoc()
    {
        if(poc==nullptr)return nullptr;
        return poc->pod;
    }


    T* DohvKraj()
    {
        if(poc==nullptr)return nullptr;

        T* rez = kraj->pod;
        if(poc==kraj)
        {
            poc=nullptr;
            kraj=nullptr;

        }else
        {
            elem* p = poc;
            while(p->next!=kraj)p=p->next;
            kraj = p;
            kraj->next=nullptr;

        }
        return rez;

    }

};



#endif //LISTA_HPP
