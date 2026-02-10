//
// Created by os on 8/7/24.
//

#ifndef riscv_HPP
#define riscv_HPP

#include "../lib/hw.h"


class riscv {
public:


    static void popSppSpie();
    static void pushReg();
    static void popReg();


    //citanje scause
    static uint64 r_scause();

    //pisi u scause
    static void w_scause(uint64 scause);

    //citanje sepc
    static uint64 r_sepc();

    //pistanje u sepc
    static void w_sepc(uint64 sepc);

    //citanje stvec
    static uint64 r_stvec();

    //pisanje stvec
    static void w_stvec(uint64 stvec);

    //citanje stval
    static uint64 r_stval();

    //pisanje stval
    static void w_stval(uint64 stval);

    enum bitMaskSip
    {
        SIP_SSIE = (1<<1),
        SIP_STIE = (1<<5),
        SIP_SETE = (1<<9),
    };

    enum bitMaskStatus
    {
        Status_SPP=(1<<8),
    };

    //mask set register sstatus
    static void ms_sstatus(uint64 mask);

    //mask clear register sstatus
    static void mc_sstatus(uint64 mask);

    //citanje sstatus
    static uint64 r_sstatus();

    //pisanje sstatus
    static void w_sstatus(uint64 sstatus);

    static void PrekidnaRutina();


    // mask set register sip
    static void ms_sip(uint64 mask);

    // mask clear register sip
    static void mc_sip(uint64 mask);


    // prelazak u korisnicki rezim
    static void changePriv();
private:

    static void IspitajPrekid();

};

inline uint64 riscv::r_scause()
{
    uint64 volatile scause;
    __asm__ volatile("csrr %[scause] , scause" : [scause] "=r"(scause));
    return scause;
}

inline void riscv::w_scause(uint64 scause)
{
    __asm__ volatile("csrw scause,%[scause]" : : [scause] "r" (scause));
}

inline uint64 riscv::r_sepc()
{
    uint64 volatile sepc;
    __asm__ volatile("csrr %[sepc] , sepc" : [sepc] "=r"(sepc));
    return sepc;
}

inline void riscv::w_sepc(uint64 sepc)
{
    __asm__ volatile("csrw sepc,%[sepc]" : : [sepc] "r" (sepc));
}


inline uint64 riscv::r_stvec()
{
    uint64 volatile stvec;
    __asm__ volatile("csrr %[stvec] , stvec" : [stvec] "=r"(stvec));
    return stvec;
}

inline void riscv::w_stvec(uint64 stvec)
{
    __asm__ volatile("csrw stvec,%[stvec]" : : [stvec] "r" (stvec));
}

inline uint64 riscv::r_stval()
{
    uint64 volatile stval;
    __asm__ volatile("csrr %[stval] , stval" : [stval] "=r"(stval));
    return stval;
}

inline void riscv::w_stval(uint64 stval)
{
    __asm__ volatile("csrw stval,%[stval]" : : [stval] "r" (stval));

}

inline void riscv::ms_sstatus(uint64 mask)
{
    __asm__ volatile("csrs sstatus, %[mask]" : : [mask] "r"(mask));
}

inline void riscv::mc_sstatus(uint64 mask)
{
    __asm__ volatile("csrc sstatus, %[mask]" : : [mask] "r"(mask));
}

inline uint64 riscv::r_sstatus()
{
    uint64 volatile sstatus;
    __asm__ volatile("csrr %[sstatus] , sstatus" : [sstatus] "=r"(sstatus));
    return sstatus;
}

inline void riscv::w_sstatus(uint64 sstatus)
{
    __asm__ volatile("csrw sstatus , %[sstatus]" : :[sstatus] "r"(sstatus));
}


inline void riscv::ms_sip(uint64 mask) {
    __asm__ volatile ("csrs sip, %[mask]" : : [mask] "r"(mask));
}

inline void riscv::mc_sip(uint64 mask) {
    __asm__ volatile ("csrc sip, %[mask]" : : [mask] "r"(mask));
}

inline void riscv::changePriv()
{

}




#endif //riscv_HPP
