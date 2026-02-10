//
// Created by marko on 20.4.22..
//

#include "../h/print.hpp"


#include "../h/syscall_c.hpp"
#include "../lib/console.h"

void printString2(char const *string)
{
    //uint64 sstatus = riscv::r_sstatus();
    //riscv::mc_sstatus(riscv::SIP_SSIE);

    while (*string != '\0')
    {
        __putc(*string);
        string++;
    }
    //riscv::ms_sstatus(sstatus & riscv::SIP_SSIE ? riscv::SIP_SSIE : 0);
}

void printInteger2(uint64 integer)
{
    uint64 sstatus = riscv::r_sstatus();
    riscv::mc_sstatus(riscv::SIP_SSIE);

    static char digits[] = "0123456789";
    char buf[16];
    int i, neg;
    uint x;

    neg = 0;
    if (integer < 0)
    {
        neg = 1;
        x = -integer;
    } else
    {
        x = integer;
    }

    i = 0;
    do
    {
        buf[i++] = digits[x % 10];
    } while ((x /= 10) != 0);
    if (neg)
        buf[i++] = '-';

    while (--i >= 0)
        __putc(buf[i]);
    riscv::ms_sstatus(sstatus & riscv::SIP_SSIE ? riscv::SIP_SSIE : 0);

}