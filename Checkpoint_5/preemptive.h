#ifndef __PREEMPTIVE_H__
#define __PREEMPTIVE_H__

#define MAXTHREADS 4 
#define NO_CAR 6
//define specific type
typedef char ThreadID;
typedef void (*FunctionPtr)(void);

ThreadID ThreadCreate(FunctionPtr);
void ThreadYield(void);
void ThreadExit(void); 
//void Delay(char);
char rand(void);
void Delay(char );
char now(void);

__data __at (0x01) char parktime0 = 0;
__data __at (0x02) char parkspot0 = 0;

__data __at (0x03) char parktime1 = 0;
__data __at (0x04) char parkspot1 = 0;

__data __at (0x05) char parktime2 = 0;
__data __at (0x06) char parkspot2 = 0;

__data __at (0x07) char parktime3 = 0;
__data __at (0x08) char parkspot3 = 0;

__data __at (0x09) char parktime4 = 0;
__data __at (0x0A) char parkspot4 = 0;






//2 byte for each allocated variables -> use it as int
__data __at (0x20) char number;
__data __at (0x21) char temp_SP;
__data __at (0x22) char returnThreadID;
__data __at (0x23) char semaphore; // can be negative but limit up to 4 
__data __at (0x24) char i; 
__data __at(0x2D) char park_sem;   //semaphore to record the parking lot numbers
__data __at(0x2E) char park_sync;   //synchronization for parking cars

__data __at (0x30) char thread_bitmap;
__data __at (0x31) char current_ThreadID;
__data __at (0x32) char savedSP[MAXTHREADS];
__data __at (0x36) char spots[2];
__data __at (0x38) char spots_waitTime[2];
__data __at (0x3A) char car_waitTime0;
__data __at (0x3B) char car_waitTime1;
__data __at (0x3C) char car_waitTime2;
__data __at (0x3D) char car_waitTime3;
__data __at (0x3E) char car_waitTime4;
__data __at (0x3F) char time = 0;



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












//when a car gets the parking spot (what time, which spot)
//when a car exits the parking lot (what time)

/*Car (spot_time, spot_place, exit_time)
0   (01 ,       0 ,         05)
1   (02 ,       1 ,         06)
2   (06 ,       0 ,         0A)
3   (08 ,       1 ,         0E)
4   (0C ,       0 ,         14)*/

