//
// Created by os on 8/21/24.
//

#ifndef BESKONACNA_HPP
#define BESKONACNA_HPP

#include "print.hpp"
#include "syscall_c.hpp"
#include "../h/TCB.hpp"
#include "../test/printing.hpp"

class beskonacna {
public:
  static void f(void* arg){
    while(1){
        TCB::dispatch();
        //thread_dispatch();
    }

  }

  static void f2(void* arg){
    while(1){
      thread_dispatch();
    }
  }

};



#endif //BESKONACNA_HPP
