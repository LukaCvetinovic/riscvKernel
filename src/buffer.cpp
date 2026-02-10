//
// Created by os on 8/26/24.
//

#include "../h/buffer.hpp"
#include "../h/syscall_c.hpp"

buffer::buffer(){
    head=0;
    tail=0;
    sem_open(&mutex,1);
    //sem_open(&space_available,BUFFSIZE);
    space_available=new sem(BUFFSIZE);
    item_available=new sem(0);

    //sem_open(&item_available,0);
}

char buffer::bbuf_get()
{
    sem_wait(item_available);
    sem_wait(mutex);
    char c = buff[head];
    head = (head+1)%BUFFSIZE;
    sem_signal(mutex);
    sem_signal(space_available);
    return c;
}


char buffer::bbuf_get2()
{
    item_available->wait();
    mutex->wait();
    char c = buff[head];
    head = (head+1)%BUFFSIZE;
    mutex->signal();
    space_available->signal();
    return c;
}

void buffer::bbuf_put(char c)
{
    space_available->wait();
    mutex->wait();
    buff[tail]=c;
    tail=(tail+1)%BUFFSIZE;
    mutex->signal();
    item_available->signal();
}



void buffer::bbuf_close()
{
    sem_close(mutex);
    sem_close(space_available);
    sem_close(item_available);
}


