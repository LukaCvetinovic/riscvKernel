//
// Created by os on 8/26/24.
//

#ifndef CONSOLE_HPP
#define CONSOLE_HPP

#include "buffer.hpp"
#include "Semaphore.hpp"


class console {
private:
    static buffer* input;
    static buffer* output;
    static  sem* t;
public:

    static void consoleInit();

    static void consoleHandler();

    static void putcConsole(char c);
    static char getcConsole();


    static void ConsoleInputHandler(char arg);

    static void ConsoleOutputHandler(void* arg);

};



#endif //CONSOLE_HPP
