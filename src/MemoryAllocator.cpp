//
// Created by os on 8/6/24.
//

#include "../h/MemoryAllocator.hpp"

#include "../lib/console.h"


int* MemoryAllocator::mem = nullptr;
int MemoryAllocator::n = 0;
void* MemoryAllocator::start_addr=nullptr;
bool MemoryAllocator::inic=false;

void MemoryAllocator::init()
{
    mem=(int*)((char*)HEAP_START_ADDR);
    n = ((char*)HEAP_END_ADDR-(char*)HEAP_START_ADDR)/(MEM_BLOCK_SIZE+sizeof(int));
    mem[0]=n;
    for(int i=1;i<n;i++)
    {
        mem[i]=0;
    }
    start_addr = mem+n;
    inic=true;

}

void MemoryAllocator::test()
{
    if(!inic){init();}
    for(int i = 0 ; i < n ; i++)
    {
        //__putc(mem[i]);
    }
}

void* MemoryAllocator::mem_alloc(size_t size)
{
    if(!inic){init();}
    for(int i = 0;i<n;i++)
    {
        if(mem[i]>=static_cast<int>(size))
        {
            if(mem[i]>=static_cast<int>(size))mem[i+size]=mem[i]-static_cast<int>(size);
            mem[i]=-static_cast<int>(size);
            return (char*)start_addr+i*MEM_BLOCK_SIZE;
        }
    }
    return nullptr;
}



int MemoryAllocator::mem_free(void* pok)
{
    if(!inic){init();}
    int broj_bloka = ((char*)pok-(char*)start_addr)/MEM_BLOCK_SIZE;
    if(broj_bloka<0 || broj_bloka>=n)return -2;
    if(mem[broj_bloka]>=0)return -1;
    int br_bloka2 = -1;
    for(int i = broj_bloka;i>0;i--)
    {
        if(mem[i]<0)
        {
            mem[broj_bloka]=-mem[broj_bloka];
            break;
        }else if(mem[i]>0)
        {
            mem[i]+=-mem[broj_bloka];
            mem[broj_bloka]=0;
            br_bloka2=i;
            break;
        }
    }

    if(broj_bloka==0)
    {
        mem[broj_bloka]=-mem[broj_bloka];
    }

    if(br_bloka2!=-1)broj_bloka=br_bloka2;

    for(int i = broj_bloka+1;i<n;i++)
    {
        if(mem[i]>0)
        {
            mem[broj_bloka]+=mem[i];
            mem[i]=0;
            break;
        }else if(mem[i]<0)break;
    }
    return 0;
}

