#ifndef __PREEMPTIVE_H__
#define __PREEMPTIVE_H__

#define MAXTHREADS 4 

//define specific type
typedef char ThreadID;
typedef void (*FunctionPtr)(void);

ThreadID ThreadCreate(FunctionPtr);
void ThreadYield(void);
void ThreadExit(void);
void LastThreadRecord(); 

//2 byte for each allocated variables -> use it as int
__data __at (0x20) char countThread = 0;
__data __at (0x21) char temp_SP;
__data __at (0x22) char returnThreadID;
__data __at (0x23) char semaphore; // can be negative but limit up to 4 
__data __at (0x24) char i; 


__data __at (0x30) char thread_bitmap;
__data __at (0x31) char current_ThreadID;
__data __at (0x32) char savedSP[MAXTHREADS];
__data __at (0x36) char LastProduce;


#define CNAME(s) _ ## s
#define CONCAT_NATIVE(a, b) a ## b
#define CONCAT(a, b) CONCAT_NATIVE(a, b)
#define LABEL(label) label ## $
#define SHARP_ZERO #0
#define SHARP_ONE #1
#define SHARP_MAX #0xFF 


#define SemaphoreCreate(s, n){ \
    __asm\
        MOV	CNAME(s),  CONCAT(SHARP_ZERO, n)\
    __endasm ;\
} ;
//non-busy waiting
/*EA = 0; \
    for( i = 0; i < MAXTHREADS; i++){ \
        waiting_list[i] = 0; \
    } \
    EA = 1; \
*/

#define SemaphoreSignal(s){\
    __asm \
        INC	CNAME(s)\
                \
    __endasm; \
}\


#define SemaphoreWait(s){\
    SemaphoreWaitBody(s, __COUNTER__);\
}\

#define SemaphoreWaitBody(S, label){ \
    __asm \
        LABEL(label): SETB IE.7 \
        CLR IE.7 \
        MOV ACC, CNAME(S)       ;; read value of _S into ACC (where S is semaphore) \
        JZ  LABEL(label)        ;; conditionally jump(s) back to label if ACC <= 0  \
        JB ACC.7, LABEL(label)  ;; if ACC.7 is 1, the accumulator is negative \
                                ;; fall-through to drop out of while-loop \
        dec  CNAME(S) \
        SETB IE.7 \
    __endasm ;\
}\


#endif // __PREEMPTIVE_H__
