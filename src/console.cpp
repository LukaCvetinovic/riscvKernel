//
// Created by os on 8/26/24.
//

#include "../h/console.hpp"
#include "../lib/console.h"



#include "../h/syscall_c.hpp"


#include "../test/printing.hpp"

buffer* console::input;
buffer* console::output;
sem* console::t;



void console::consoleInit()
{
    //Mutex->open();
    output = new buffer();
    input = new buffer();
    sem_open(&t,0);
}


char console::getcConsole()
{

    char c = input->bbuf_get2();
    return c;
}


void console::putcConsole(char c)
{
    output->bbuf_put(c);
}

void console::ConsoleInputHandler(char arg)
{
    input->bbuf_put(arg);
}

void console::ConsoleOutputHandler(void* arg)
{
    while(true)
    {
        while((*((uint8 *) CONSOLE_STATUS) & CONSOLE_TX_STATUS_BIT)){
            *(uint8 *) (CONSOLE_TX_DATA) = output->bbuf_get();
        }
        thread_dispatch();
    }
}



