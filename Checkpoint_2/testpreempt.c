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

__data __at(0x2E) char sharedMemoryBuffer = 'A';   //for storing the alphabet
__data __at(0x2F) bool dataAvailable;        //True if the data is available to read       


/* [8 pts] for this function
 * the producer in this test program generates one characters at a
 * time from 'A' to 'Z' and starts from 'A' again. The shared buffer
 * must be empty in order for the Producer to write.
 */
void Producer(void)
{
    /*
         * @@@ [2 pt]
         * initialize producer data structure, and then enter
         * an infinite loop (does not return)
         */

    __asm
        MOV 0X2E,#0X40
    __endasm;


    
    while (1){
        
        /* @@@ [6 pt]
                 * wait for the buffer to be available, 
                 * and then write the new data into the buffer */

        //poll buffer, full->yield to read

        if(dataAvailable){
            //ThreadYield();
        }

        else{
            //if the alphabet is Z, should be 'A' next

            if(sharedMemoryBuffer == 'Z'){
                sharedMemoryBuffer = 'A';
            }
            else{
                sharedMemoryBuffer++;
            }

            //make the buffer available to read again
            //the next loop would yield
            dataAvailable = true;
        }
    }
}

/* [10 pts for this function]
 * the consumer in this test program gets the next item from
 * the queue and consume it and writes it to the serial port.
 * The Consumer also does not return.
 */
void Consumer(void){
    /* @@@ [2 pt] initialize Tx for polling */
    /*use UART polling version*/

    // TMOD is also assigned by the Bootstrap code to set up the timer interrupt in timer-0 for preemption.
    //"|=" preserves the Bootstrap code’s setting.
    TMOD |= 0x20;
    TH1 = (char)-6;
    SCON = 0x50;
    TR1 = 1;
    TI = 1;
    while (1){
        /* @@@ [2 pt] wait for new data from producer
                 * @@@ [6 pt] write data to serial port Tx, 
                 * poll for Tx to finish writing (TI),
                 * then clear the flag
                 */
        
        if(dataAvailable){
            while(!TI){}
            
            SBUF = sharedMemoryBuffer;

            dataAvailable = false;
            TI = 0;
        }
        //1.when finish reading the data->empty buffer
        //2.when the dataAvailable is False->originally do not exist data
        //ThreadYield();
    }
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

    sharedMemoryBuffer = 'A';

    dataAvailable = false;
    FunctionPtr p = Producer;
    //create a new thread for producer
    ThreadCreate(Producer);
    
    //call Consumer
    Consumer();    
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
