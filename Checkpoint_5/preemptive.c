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
            PUSH DPH            \
            PUSH DPL            \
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
    
    //__asm 
    //    MOV TH0, #0XD8 
    //    MOV TL0, #0XF0 
    //__endasm;

    IE = 0x82;                              // enable timer 0 interrupt,
    TR0 = 1;                                // start running timer0
    SemaphoreCreate(mutex, 1)
    SemaphoreCreate(full, 0)
    SemaphoreCreate(empty, MAXTHREADS)
    current_ThreadID = ThreadCreate(main);  //create thread for main and set current threadID
    RESTORESTATE;                           //restore
}

/*
 * ThreadCreate() creates a thread data structure so it is ready
 * to be restored (context switched in).
 * The function pointer itself should take no argument and should
 * return no argument.
 */
char now(void){
    return time;
}

ThreadID ThreadCreate(FunctionPtr fp)
{
    SemaphoreWait(empty);
    returnThreadID = 0;
    temp_SP = SP; //since the sp would change when creating new thread
    do{
        
        if(!((thread_bitmap >> returnThreadID) & 1)){
            SP = ((4 + returnThreadID) << 4) - 1;
            savedSP[returnThreadID] = SP;
            EA= 0;
            i = (returnThreadID << 3);
            __asm 
                MOV PSW, _i
            __endasm;
            EA = 1;
            break;
        }
        returnThreadID++;

    }while(1);

    thread_bitmap += (1 << returnThreadID);
    __asm 
        PUSH DPL
        PUSH DPH
        MOV B, #0x00
        PUSH B
        PUSH B
        PUSH B
        PUSH B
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

    SemaphoreSignal(full);
    return returnThreadID;
}


/*
 * this is called by a running thread to yield control to another
 * thread.  ThreadYield() saves the context of the current
 * running thread, picks another thread (and set the current thread
 * ID to it), if any, and then restores its state.
 */

char rand(){
    //i += (i * 7621);
    i += 1;
    while(i >= 50){
        i -= 50;
    }
    return i;
}




void myTimer0Handler(void) {
    //__asm 
    //    MOV TH0, #0XD8 
    //    MOV TL0, #0XF0 
    //__endasm;
    EA = 0; // don't do __critial
    SAVESTATE;
    __asm
        MOV DPL, R0
        MOV DPH, R1
    __endasm;
    __asm
        INC _time 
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
        
        if(spots_waitTime[0] == time){
            current_ThreadID = spots[0];
            break;
        }
        if(spots_waitTime[1] == time){
            current_ThreadID = spots[1];
            break;
        }
        if(current_ThreadID == 0){
            if((thread_bitmap >> current_ThreadID) & 1) break;
            else continue;
        }
        if(current_ThreadID == 1){
            if((thread_bitmap >> current_ThreadID) & 1 ){
                break;
            } 
            else continue;
        }
        if(current_ThreadID == 2){
            if((thread_bitmap >> current_ThreadID) & 1 ){
                break;
            } 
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



void ThreadYield(void){
    SAVESTATE;
    __asm 
        MOV DPL, r0 
        MOV DPH, r1 
    __endasm ; 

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
        if(spots_waitTime[0] == time && spots[0] != NO_CAR){
            current_ThreadID = spots[0];
            break;
        }
        if(spots_waitTime[1] == time && spots[1] != NO_CAR){
            current_ThreadID = spots[1];
            break;
        }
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
        MOV r0, DPL 
        MOV r1, DPH 
    __endasm ; 
    RESTORESTATE;
}





/*
 * ThreadExit() is called by the thread's own code to terminate
 * itself.  It will never return; instead, it switches context
 * to another thread.
 */
void ThreadExit(void)
{
    
    i = 1 << current_ThreadID;
    thread_bitmap -= i;

    if (thread_bitmap == 0) {
        while(1);
    }

    SemaphoreWait(full);
    SemaphoreSignal(empty);
    //while(1);
    ThreadYield();
}

//把threadExit and ThreadCreate 做完調整
//先測試這樣跑步跑得動
//下一步要寫park
//