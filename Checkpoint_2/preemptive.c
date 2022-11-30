#include <8051.h>

#include "preemptive.h"
#define MAXTHREADS 4
/*
 * @@@ [2 pts] declare the static globals here using 
 *        __data __at (address) type name; syntax
 * manually allocate the addresses of these variables, for
 * - saved stack pointers (MAXTHREADS) V
 * - current thread ID V
 * - a bitmap for which thread ID is a valid thread; V
 *   maybe also a count, but strictly speaking not necessary
 * - plus any temporaries that you need.
 */
//2 byte for each allocated variables -> use it as int
__data __at (0x30) char thread_bitmap;
__data __at (0x31) char current_ThreadID;
__data __at (0x32) char savedSP[MAXTHREADS];
__data __at (0x20) char countThread = 0;
__data __at (0x21) char temp_SP;
__data __at (0x22) char returnThreadID;
/*
 * @@@ [8 pts]
 * define a macro for saving the context of the current thread by
 * 1) push ACC, B register, Data pointer registers (DPL, DPH), PSW
 * 2) save SP into the saved Stack Pointers array
 *   as indexed by the current thread ID.
 * Note that 1) should be written in assembly, 
 *     while 2) can be written in either assembly or C
 */
#define SAVESTATE               \
    {                           \
        __asm                   \
            PUSH ACC            \
            PUSH B              \
            PUSH DPL            \
            PUSH DPH            \
            PUSH PSW            \
                                \
            MOV B, r0           \
            MOV A, #_savedSP    \
            ADD A, _current_ThreadID      \
            MOV r0, A           \
            MOV @r0, _SP       \
            MOV r0, B           \
        __endasm;               \
    };\

/*
 * @@@ [8 pts]
 * define a macro for restoring the context of the current thread by
 * essentially doing the reverse of SAVESTATE:
 * 1) assign SP to the saved SP from the saved stack pointer array
 * 2) pop the registers PSW, data pointer registers, B reg, and ACC
 * Again, popping must be done in assembly but restoring SP can be
 * done in either C or assembly.
 */
#define RESTORESTATE            \
    {                           \
                                \
        __asm                   \
            MOV B, r0           \
            MOV	A, #_savedSP    \
            ADD	A, _current_ThreadID \
            MOV	r0, a           \
            MOV	_SP, @r0        \
            MOV r0, B           \
            POP PSW             \
            POP DPL             \
            POP DPH             \
            POP B               \
            POP ACC             \
                __endasm;       \
    }                           
                        

    /* 
  * we declare main() as an extern so we can reference its symbol
  * when creating a thread for it.
  */

    extern void
    main(void);

/*
 * Bootstrap is jumped to by the startup code to make the thread for
 * main, and restore its context so the thread can run.
 */

void Bootstrap(void)
{
    /*
       * @@@ [2 pts] 
       * initialize data structures for threads (e.g., mask)
       *
       * optional: move the stack pointer to some known location
       * only during bootstrapping. by default, SP is 0x07.
       *
       * @@@ [2 pts]
       *     create a thread for main; be sure current thread is
       *     set to this thread ID, and restore its context,
       *     so that it starts running main().
       */

    thread_bitmap = 0x00;                   //initialize thread mgr vars
    TMOD = 0;                               // timer 0 mode 0 -> 13-bit timer, interrupt when 1FFF (13-bit) to 0000,
    IE = 0x82;                              // enable timer 0 interrupt,
    TR0 = 1;                                // start running timer0
    current_ThreadID = ThreadCreate(main);  //create thread for main and set current threadID
    RESTORESTATE;                           //restore
}

/*
 * ThreadCreate() creates a thread data structure so it is ready
 * to be restored (context switched in).
 * The function pointer itself should take no argument and should
 * return no argument.
 */
ThreadID ThreadCreate(FunctionPtr fp)
{
    /*
         * @@@ V[2 pts] 
         * check to see we have not reached the max #threads.
         * if so, return -1, which is not a valid thread ID.
         */
    
    /*
         * @@@ V[5 pts]
         *     otherwise, find a thread ID that is not in use,
         *     and grab it. (can check the bit mask for threads),
         *
         * @@@ [18 pts] below
         * a. V update the bit mask 
                (and increment thread count, if you use a thread count, 
              but it is optional)
           b. V calculate the starting stack location for new thread
           c. ###save the current SP in a temporary
              V set SP to the starting location for the new thread
           d. v push the return address fp (2-byte parameter to
              ThreadCreate) onto stack so it can be the return
              address to resume the thread. Note that in SDCC
              convention, 2-byte ptr is passed in DPTR.  but
              push instruction can only push it as two separate
              registers, DPL and DPH.
           e. V we want to initialize the registers to 0, so we
              assign a register to 0 and push it four times
              for ACC, B, DPL, DPH.  Note: push #0 will not work
              because push takes only direct address as its operand,
              but it does not take an immediate (literal) operand.
           f. V finally, we need to push PSW (processor status word)
              register, which consist of bits
               CY AC F0 RS1 RS0 OV UD P
              all bits can be initialized to zero, except <RS1:RS0>
              which selects the register bank.  
              Thread 0 uses bank 0, Thread 1 uses bank 1, etc.
              Setting the bits to 00B, 01B, 10B, 11B will select 
              the register bank so no need to push/pop registers
              R0-R7.  So, set PSW to 
              00000000B for thread 0, 00001000B for thread 1,
              00010000B for thread 2, 00011000B for thread 3.
           g. v write the current stack pointer to the saved stack
              pointer array for this newly created thread ID
           h. v set SP to the saved SP in step c.
           i. finally, return the newly created thread ID.
         */
    if(countThread == MAXTHREADS){ //0000 1111
        return -1;
    }
    else{
        EA = 0;
        __critical {
            temp_SP = SP; //since the sp would change when creating new thread
            //find the unused stack with the bitmap
            if(countThread == 0){ //0000 0000
                countThread++;
                returnThreadID = 0;
                savedSP[0] = 0x3F;
                
                SP = 0x3F;
                __asm 
                    MOV PSW, #0X00
                __endasm;
            }
            else if(countThread == 1){ //0000 0010
                countThread++;
                returnThreadID = 1;
                savedSP[1] = 0x4F;
                SP = 0x4F;
                __asm 
                    MOV PSW, #0X08
                __endasm;
            }
            else if(countThread == 2){// 0000 0100
                countThread++;
                returnThreadID = 2;
                savedSP[2] = 0x5F;
                SP = 0x5F;
                __asm 
                    MOV PSW, #0X10
                __endasm;
            }
            else{ //0000 1000
                countThread++;
                returnThreadID = 3;
                savedSP[3] = 0x6F;
                SP = 0x6F; 
                __asm 
                    MOV PSW, #0X18
                __endasm;
            }

            thread_bitmap += (1 << returnThreadID);
            __asm 
                PUSH DPL
                PUSH DPH
                MOV A, 0X00
                MOV B, 0X00
                MOV DPL, 0X00
                MOV DPH, 0X00
                PUSH ACC
                PUSH B
                PUSH DPL
                PUSH DPH
                PUSH PSW
            __endasm;
            
            //savedSP[returnThreadID] = SP;
            __asm                   \
                MOV B, r0           \
                MOV A, #_savedSP    \
                ADD A, _returnThreadID      \
                MOV r0, A           \
                MOV @r0, _SP       \
                MOV r0, B           \
            __endasm;               \

            SP = temp_SP;
        } 
        EA = 1;   
    }
    
    return returnThreadID;
}


/*
 * this is called by a running thread to yield control to another
 * thread.  ThreadYield() saves the context of the current
 * running thread, picks another thread (and set the current thread
 * ID to it), if any, and then restores its state.
 */






void myTimer0Handler(void) {
    EA = 0; // don't do __critial
    SAVESTATE;
    __asm
        MOV DPL, R0
        MOV DPH, R1
    __endasm;

    do
    {
        /*
                * @@@ [8 pts] do round-robin policy for now.
                * V find the next thread that can run and 
                * V set the current thread ID to it,
                * so that it can be restored (by the last line of 
                * this function).
                * there should be at least one thread, so this loop
                * will always terminate.
                */
        
        current_ThreadID++;
        if(current_ThreadID >= 4) current_ThreadID = 0;
        if(current_ThreadID == 0){
            if((thread_bitmap >> current_ThreadID) & 1) break;
            else continue;
        }
        if(current_ThreadID == 1){
            if((thread_bitmap >> current_ThreadID) & 1) break;
            else continue;
        }
        if(current_ThreadID == 2){
            if((thread_bitmap >> current_ThreadID) & 1) break;
            else continue;
        }
        if(current_ThreadID == 3){
            if((thread_bitmap >> current_ThreadID) & 1) break;
            else continue;
        }
    } while (1);

    __asm
        MOV R0, DPL
        MOV R1, DPH 
    __endasm;

    RESTORESTATE;
    
    EA = 1;
    __asm
        reti
    __endasm;
}





/*
 * ThreadExit() is called by the thread's own code to terminate
 * itself.  It will never return; instead, it switches context
 * to another thread.
 */
void ThreadExit(void)
{
    /*
         * clear the bit for the current thread from the
         * bit mask, decrement thread count (if any),
         * and set current thread to another valid ID.
         * Q: What happens if there are no more valid threads?
         */

    RESTORESTATE;

}