#include <8051.h>

#include <stdbool.h>
#include "preemptive.h"

/* 
 * @@@ [2pt] 
 * declare your global variables here, for the shared buffer 
 * between the producer and consumer.  
 * Hint: you may want to manually designate the location for the 
 * variable.  you can use
 *        __data __at (0x30) type var; 
 * to declare a variable var of the type
 */ 
#define MAXBUFFER 3
__data __at (0x25) char mutex; 
__data __at (0x26) char full; 
__data __at (0x27) char empty; 
__data __at(0x28) char sharedMemoryBuffer[MAXBUFFER];   //3-deep char buffer
__data __at(0x2B) char queue_head;   //index where we dequeue
__data __at(0x2C) char queue_tail;   //index where we enqueue
__data __at(0x2F) char cars;   //to check how many cars have been produced


#define print(c)\
    while(!TI){}\
    SBUF = c;\
    TI = 0;\

#define printnum(num)\
    if(num > 200){\
        print('2')\
        num -= 200;\
    }\
    if(num > 100){\
        print('1')\
        num -= 100;\
    }\
    number = num / 10;\
    number = '0' + number;\
    print(number)\
    num %= 10;\
    num = '0' + num;\
    print(num);\


#define output()\
    EA = 0;\
    print('C')\
    print('a')\
    print('r')\
    print('\t')\
    print('(')\
    print('s')\
    print('p')\
    print('o')\
    print('t')\
    print('_')\
    print('t')\
    print('i')\
    print('m')\
    print('e')\
    print(',')\
    print('\t')\
    print('s')\
    print('p')\
    print('o')\
    print('t')\
    print('_')\
    print('p')\
    print('l')\
    print('a')\
    print('c')\
    print('e')\
    print(',')\
    print('\t')\
    print('e')\
    print('x')\
    print('i')\
    print('t')\
    print('_')\
    print('t')\
    print('i')\
    print('m')\
    print('e')\
    print(')')\
    print('\n')\
    print('0')\
    print('\t')\
    print('(')\
    printnum(parktime0)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(parkspot0)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(car_waitTime0)\
    print(')')\
    print('\n')\
    print('1')\
    print('\t')\
    print('(')\
    printnum(parktime1)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(parkspot1)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(car_waitTime1)\
    print(')')\
    print('\n')\
    print('2')\
    print('\t')\
    print('(')\
    printnum(parktime2)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(parkspot2)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(car_waitTime2)\
    print(')')\
    print('\n')\
    print('3')\
    print('\t')\
    print('(')\
    printnum(parktime3)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(parkspot3)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(car_waitTime3)\
    print(')')\
    print('\n')\
    print('4')\
    print('\t')\
    print('(')\
    printnum(parktime4)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(parkspot4)\
    print(' ')\
    print(',')\
    print('\t')\
    print('\t')\
    printnum(car_waitTime4)\
    print(')')\
    print('\n')\
    EA = 1;\

//#define Delay(wait_time)\
//    while(wait_time > time);\

void Delay(char wait_time){
    while(wait_time > time);
    return;
}

//the main function of park car
void Park0(){
    SemaphoreWait(park_sem);
    SemaphoreWait(park_sync);
    parktime0 = time;//for print
    if(spots[0] == NO_CAR){
        parkspot0 = 0;//for print
        spots[0] = current_ThreadID;
        car_waitTime0 = time + rand();
        spots_waitTime[0] = car_waitTime0;
    }else{
        parkspot0 = 1;//for print
        spots[1] = current_ThreadID;
        car_waitTime0 = time + rand();
        spots_waitTime[1] = car_waitTime0;
    }
    SemaphoreSignal(park_sync);
    Delay(car_waitTime0);
    car_waitTime0 = now();
    SemaphoreWait(park_sync);
    if(spots[0] == current_ThreadID){
        spots[0] = NO_CAR;
    }
    else{
        spots[1] = NO_CAR;
    }
    SemaphoreSignal(park_sync);
    SemaphoreSignal(park_sem);
    __asm                   
        INC	_cars
    __endasm;
    ThreadExit();
}


void Park1(){
    SemaphoreWait(park_sem);
    SemaphoreWait(park_sync);
    parktime1 = time;
    if(spots[0] == NO_CAR){
        parkspot1 = 0;
        spots[0] = current_ThreadID;
        car_waitTime1 = time + rand();
        spots_waitTime[0] = car_waitTime1;
    }else{
        parkspot1 = 1;
        spots[1] = current_ThreadID;
        car_waitTime1 = time + rand();
        spots_waitTime[1] = car_waitTime1;
    }
    SemaphoreSignal(park_sync);
    Delay(car_waitTime1);
    car_waitTime1 = now();
    SemaphoreWait(park_sync);
    if(spots[0] == current_ThreadID){
        spots[0] = NO_CAR;
    }
    else{
        spots[1] = NO_CAR;
    }
    SemaphoreSignal(park_sync);
    SemaphoreSignal(park_sem);
    __asm                   
        INC	_cars
    __endasm;
    ThreadExit();
}

void Park2(){
    SemaphoreWait(park_sem);
    SemaphoreWait(park_sync);
    parktime2 = time;
    if(spots[0] == NO_CAR){
        parkspot2 = 0;
        spots[0] = current_ThreadID;
        car_waitTime2 = time + rand();
        spots_waitTime[0] = car_waitTime2;
    }else{
        parkspot2 = 1;
        spots[1] = current_ThreadID;
        car_waitTime2 = time + rand();
        spots_waitTime[1] = car_waitTime2;
    }
    SemaphoreSignal(park_sync);
    Delay(car_waitTime2);
    car_waitTime2 = now();
    SemaphoreWait(park_sync);
    if(spots[0] == current_ThreadID){
        spots[0] = NO_CAR;
    }
    else{
        spots[1] = NO_CAR;
    }
    SemaphoreSignal(park_sync);
    SemaphoreSignal(park_sem);
    __asm                   
        INC	_cars
    __endasm;
    ThreadExit();
}


void Park3(){
    SemaphoreWait(park_sem);
    SemaphoreWait(park_sync);
    parktime3 = time;
    if(spots[0] == NO_CAR){
        parkspot3 = 0;
        spots[0] = current_ThreadID;
        car_waitTime3 = time + rand();
        spots_waitTime[0] = car_waitTime3;
    }else{
        parkspot3 = 1;
        spots[1] = current_ThreadID;
        car_waitTime3 = time + rand();
        spots_waitTime[1] = car_waitTime3;
    }
    SemaphoreSignal(park_sync);
    Delay(car_waitTime3);
    car_waitTime3 = now();
    SemaphoreWait(park_sync);
    if(spots[0] == current_ThreadID){
        spots[0] = NO_CAR;
    }
    else{
        spots[1] = NO_CAR;
    }
    SemaphoreSignal(park_sync);
    SemaphoreSignal(park_sem);
    __asm                   
        INC	_cars
    __endasm;
    ThreadExit();
}


void Park4(){
    SemaphoreWait(park_sem);
    SemaphoreWait(park_sync);
    parktime4 = time;
    if(spots[0] == NO_CAR){
        parkspot4 = 0;
        spots[0] = current_ThreadID;
        car_waitTime4 = time + rand();
        spots_waitTime[0] = car_waitTime4;
    }else{
        parkspot4 = 1;
        spots[1] = current_ThreadID;
        car_waitTime4 = time + rand();
        spots_waitTime[1] = car_waitTime4;
    }
    SemaphoreSignal(park_sync);
    Delay(car_waitTime4);
    car_waitTime4 = now();
    SemaphoreWait(park_sync);
    if(spots[0] == current_ThreadID){
        spots[0] = NO_CAR;
    }
    else{
        spots[1] = NO_CAR;
    }
    SemaphoreSignal(park_sync);
    SemaphoreSignal(park_sem);

    __asm                   
        INC	_cars
    __endasm;
    ThreadExit();
}

/* [5 pts for this function]
 * main() is started by the thread bootstrapper as thread-0.
 * It can create more thread(s) as needed:
 * one thread can act as producer and another as consumer.
 */
void main(void)
{
    /* 
           * @@@ [1 pt] initialize globals 
           * @@@ [4 pt] set up Producer and Consumer.
           * Because both are infinite loops, there is no loop
           * in this function and no return.
           */
    TMOD |= 0x20;
    TH1 = (char)-6;
    SCON = 0x50;
    TR1 = 1;
    TI = 1;
    __asm 
        MOV _time, #0x00
    __endasm;
    SemaphoreCreate(park_sem, 2)
    SemaphoreCreate(park_sync, 1)
    //clear the spots
    spots[0] = NO_CAR;
    spots[1] = NO_CAR;
    cars = 0;
    queue_head = 0; //nothing to output
    queue_tail = 0;  //insert from index 0 
    //initialize the 3-deep buffer for cars

        
    ThreadCreate(Park0);
    ThreadCreate(Park1);
    ThreadCreate(Park2);
    ThreadCreate(Park3);
    ThreadCreate(Park4);
    while(thread_bitmap != 1);
    output()
    ThreadExit();
}




void _sdcc_gsinit_startup(void)
{
    __asm 
        ljmp _Bootstrap
    __endasm;
}

void _mcs51_genRAMCLEAR(void) {}
void _mcs51_genXINIT(void) {}
void _mcs51_genXRAMCLEAR(void) {}
void timer0_ISR(void) __interrupt(1) {
        
        __asm
                ljmp _myTimer0Handler
        __endasm;
}


//寫好park 了
//下一步寫delay function
