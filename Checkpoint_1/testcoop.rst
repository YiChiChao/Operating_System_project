                                      1 ;--------------------------------------------------------
                                      2 ; File Created by SDCC : free open source ANSI-C Compiler
                                      3 ; Version 4.2.0 #13081 (MINGW64)
                                      4 ;--------------------------------------------------------
                                      5 	.module testcoop
                                      6 	.optsdcc -mmcs51 --model-small
                                      7 	
                                      8 ;--------------------------------------------------------
                                      9 ; Public variables in this module
                                     10 ;--------------------------------------------------------
                                     11 	.globl __mcs51_genXRAMCLEAR
                                     12 	.globl __mcs51_genXINIT
                                     13 	.globl __mcs51_genRAMCLEAR
                                     14 	.globl __sdcc_gsinit_startup
                                     15 	.globl _main
                                     16 	.globl _Consumer
                                     17 	.globl _Producer
                                     18 	.globl _ThreadYield
                                     19 	.globl _ThreadCreate
                                     20 	.globl _CY
                                     21 	.globl _AC
                                     22 	.globl _F0
                                     23 	.globl _RS1
                                     24 	.globl _RS0
                                     25 	.globl _OV
                                     26 	.globl _F1
                                     27 	.globl _P
                                     28 	.globl _PS
                                     29 	.globl _PT1
                                     30 	.globl _PX1
                                     31 	.globl _PT0
                                     32 	.globl _PX0
                                     33 	.globl _RD
                                     34 	.globl _WR
                                     35 	.globl _T1
                                     36 	.globl _T0
                                     37 	.globl _INT1
                                     38 	.globl _INT0
                                     39 	.globl _TXD
                                     40 	.globl _RXD
                                     41 	.globl _P3_7
                                     42 	.globl _P3_6
                                     43 	.globl _P3_5
                                     44 	.globl _P3_4
                                     45 	.globl _P3_3
                                     46 	.globl _P3_2
                                     47 	.globl _P3_1
                                     48 	.globl _P3_0
                                     49 	.globl _EA
                                     50 	.globl _ES
                                     51 	.globl _ET1
                                     52 	.globl _EX1
                                     53 	.globl _ET0
                                     54 	.globl _EX0
                                     55 	.globl _P2_7
                                     56 	.globl _P2_6
                                     57 	.globl _P2_5
                                     58 	.globl _P2_4
                                     59 	.globl _P2_3
                                     60 	.globl _P2_2
                                     61 	.globl _P2_1
                                     62 	.globl _P2_0
                                     63 	.globl _SM0
                                     64 	.globl _SM1
                                     65 	.globl _SM2
                                     66 	.globl _REN
                                     67 	.globl _TB8
                                     68 	.globl _RB8
                                     69 	.globl _TI
                                     70 	.globl _RI
                                     71 	.globl _P1_7
                                     72 	.globl _P1_6
                                     73 	.globl _P1_5
                                     74 	.globl _P1_4
                                     75 	.globl _P1_3
                                     76 	.globl _P1_2
                                     77 	.globl _P1_1
                                     78 	.globl _P1_0
                                     79 	.globl _TF1
                                     80 	.globl _TR1
                                     81 	.globl _TF0
                                     82 	.globl _TR0
                                     83 	.globl _IE1
                                     84 	.globl _IT1
                                     85 	.globl _IE0
                                     86 	.globl _IT0
                                     87 	.globl _P0_7
                                     88 	.globl _P0_6
                                     89 	.globl _P0_5
                                     90 	.globl _P0_4
                                     91 	.globl _P0_3
                                     92 	.globl _P0_2
                                     93 	.globl _P0_1
                                     94 	.globl _P0_0
                                     95 	.globl _B
                                     96 	.globl _ACC
                                     97 	.globl _PSW
                                     98 	.globl _IP
                                     99 	.globl _P3
                                    100 	.globl _IE
                                    101 	.globl _P2
                                    102 	.globl _SBUF
                                    103 	.globl _SCON
                                    104 	.globl _P1
                                    105 	.globl _TH1
                                    106 	.globl _TH0
                                    107 	.globl _TL1
                                    108 	.globl _TL0
                                    109 	.globl _TMOD
                                    110 	.globl _TCON
                                    111 	.globl _PCON
                                    112 	.globl _DPH
                                    113 	.globl _DPL
                                    114 	.globl _SP
                                    115 	.globl _P0
                                    116 	.globl _dataAvailable
                                    117 	.globl _sharedMemoryBuffer
                                    118 ;--------------------------------------------------------
                                    119 ; special function registers
                                    120 ;--------------------------------------------------------
                                    121 	.area RSEG    (ABS,DATA)
      000000                        122 	.org 0x0000
                           000080   123 _P0	=	0x0080
                           000081   124 _SP	=	0x0081
                           000082   125 _DPL	=	0x0082
                           000083   126 _DPH	=	0x0083
                           000087   127 _PCON	=	0x0087
                           000088   128 _TCON	=	0x0088
                           000089   129 _TMOD	=	0x0089
                           00008A   130 _TL0	=	0x008a
                           00008B   131 _TL1	=	0x008b
                           00008C   132 _TH0	=	0x008c
                           00008D   133 _TH1	=	0x008d
                           000090   134 _P1	=	0x0090
                           000098   135 _SCON	=	0x0098
                           000099   136 _SBUF	=	0x0099
                           0000A0   137 _P2	=	0x00a0
                           0000A8   138 _IE	=	0x00a8
                           0000B0   139 _P3	=	0x00b0
                           0000B8   140 _IP	=	0x00b8
                           0000D0   141 _PSW	=	0x00d0
                           0000E0   142 _ACC	=	0x00e0
                           0000F0   143 _B	=	0x00f0
                                    144 ;--------------------------------------------------------
                                    145 ; special function bits
                                    146 ;--------------------------------------------------------
                                    147 	.area RSEG    (ABS,DATA)
      000000                        148 	.org 0x0000
                           000080   149 _P0_0	=	0x0080
                           000081   150 _P0_1	=	0x0081
                           000082   151 _P0_2	=	0x0082
                           000083   152 _P0_3	=	0x0083
                           000084   153 _P0_4	=	0x0084
                           000085   154 _P0_5	=	0x0085
                           000086   155 _P0_6	=	0x0086
                           000087   156 _P0_7	=	0x0087
                           000088   157 _IT0	=	0x0088
                           000089   158 _IE0	=	0x0089
                           00008A   159 _IT1	=	0x008a
                           00008B   160 _IE1	=	0x008b
                           00008C   161 _TR0	=	0x008c
                           00008D   162 _TF0	=	0x008d
                           00008E   163 _TR1	=	0x008e
                           00008F   164 _TF1	=	0x008f
                           000090   165 _P1_0	=	0x0090
                           000091   166 _P1_1	=	0x0091
                           000092   167 _P1_2	=	0x0092
                           000093   168 _P1_3	=	0x0093
                           000094   169 _P1_4	=	0x0094
                           000095   170 _P1_5	=	0x0095
                           000096   171 _P1_6	=	0x0096
                           000097   172 _P1_7	=	0x0097
                           000098   173 _RI	=	0x0098
                           000099   174 _TI	=	0x0099
                           00009A   175 _RB8	=	0x009a
                           00009B   176 _TB8	=	0x009b
                           00009C   177 _REN	=	0x009c
                           00009D   178 _SM2	=	0x009d
                           00009E   179 _SM1	=	0x009e
                           00009F   180 _SM0	=	0x009f
                           0000A0   181 _P2_0	=	0x00a0
                           0000A1   182 _P2_1	=	0x00a1
                           0000A2   183 _P2_2	=	0x00a2
                           0000A3   184 _P2_3	=	0x00a3
                           0000A4   185 _P2_4	=	0x00a4
                           0000A5   186 _P2_5	=	0x00a5
                           0000A6   187 _P2_6	=	0x00a6
                           0000A7   188 _P2_7	=	0x00a7
                           0000A8   189 _EX0	=	0x00a8
                           0000A9   190 _ET0	=	0x00a9
                           0000AA   191 _EX1	=	0x00aa
                           0000AB   192 _ET1	=	0x00ab
                           0000AC   193 _ES	=	0x00ac
                           0000AF   194 _EA	=	0x00af
                           0000B0   195 _P3_0	=	0x00b0
                           0000B1   196 _P3_1	=	0x00b1
                           0000B2   197 _P3_2	=	0x00b2
                           0000B3   198 _P3_3	=	0x00b3
                           0000B4   199 _P3_4	=	0x00b4
                           0000B5   200 _P3_5	=	0x00b5
                           0000B6   201 _P3_6	=	0x00b6
                           0000B7   202 _P3_7	=	0x00b7
                           0000B0   203 _RXD	=	0x00b0
                           0000B1   204 _TXD	=	0x00b1
                           0000B2   205 _INT0	=	0x00b2
                           0000B3   206 _INT1	=	0x00b3
                           0000B4   207 _T0	=	0x00b4
                           0000B5   208 _T1	=	0x00b5
                           0000B6   209 _WR	=	0x00b6
                           0000B7   210 _RD	=	0x00b7
                           0000B8   211 _PX0	=	0x00b8
                           0000B9   212 _PT0	=	0x00b9
                           0000BA   213 _PX1	=	0x00ba
                           0000BB   214 _PT1	=	0x00bb
                           0000BC   215 _PS	=	0x00bc
                           0000D0   216 _P	=	0x00d0
                           0000D1   217 _F1	=	0x00d1
                           0000D2   218 _OV	=	0x00d2
                           0000D3   219 _RS0	=	0x00d3
                           0000D4   220 _RS1	=	0x00d4
                           0000D5   221 _F0	=	0x00d5
                           0000D6   222 _AC	=	0x00d6
                           0000D7   223 _CY	=	0x00d7
                                    224 ;--------------------------------------------------------
                                    225 ; overlayable register banks
                                    226 ;--------------------------------------------------------
                                    227 	.area REG_BANK_0	(REL,OVR,DATA)
      000000                        228 	.ds 8
                                    229 ;--------------------------------------------------------
                                    230 ; internal ram data
                                    231 ;--------------------------------------------------------
                                    232 	.area DSEG    (DATA)
                           00002E   233 _sharedMemoryBuffer	=	0x002e
                           00002F   234 _dataAvailable	=	0x002f
                                    235 ;--------------------------------------------------------
                                    236 ; overlayable items in internal ram
                                    237 ;--------------------------------------------------------
                                    238 ;--------------------------------------------------------
                                    239 ; Stack segment in internal ram
                                    240 ;--------------------------------------------------------
                                    241 	.area	SSEG
      000021                        242 __start__stack:
      000021                        243 	.ds	1
                                    244 
                                    245 ;--------------------------------------------------------
                                    246 ; indirectly addressable internal ram data
                                    247 ;--------------------------------------------------------
                                    248 	.area ISEG    (DATA)
                                    249 ;--------------------------------------------------------
                                    250 ; absolute internal ram data
                                    251 ;--------------------------------------------------------
                                    252 	.area IABS    (ABS,DATA)
                                    253 	.area IABS    (ABS,DATA)
                                    254 ;--------------------------------------------------------
                                    255 ; bit data
                                    256 ;--------------------------------------------------------
                                    257 	.area BSEG    (BIT)
                                    258 ;--------------------------------------------------------
                                    259 ; paged external ram data
                                    260 ;--------------------------------------------------------
                                    261 	.area PSEG    (PAG,XDATA)
                                    262 ;--------------------------------------------------------
                                    263 ; external ram data
                                    264 ;--------------------------------------------------------
                                    265 	.area XSEG    (XDATA)
                                    266 ;--------------------------------------------------------
                                    267 ; absolute external ram data
                                    268 ;--------------------------------------------------------
                                    269 	.area XABS    (ABS,XDATA)
                                    270 ;--------------------------------------------------------
                                    271 ; external initialized ram data
                                    272 ;--------------------------------------------------------
                                    273 	.area XISEG   (XDATA)
                                    274 	.area HOME    (CODE)
                                    275 	.area GSINIT0 (CODE)
                                    276 	.area GSINIT1 (CODE)
                                    277 	.area GSINIT2 (CODE)
                                    278 	.area GSINIT3 (CODE)
                                    279 	.area GSINIT4 (CODE)
                                    280 	.area GSINIT5 (CODE)
                                    281 	.area GSINIT  (CODE)
                                    282 	.area GSFINAL (CODE)
                                    283 	.area CSEG    (CODE)
                                    284 ;--------------------------------------------------------
                                    285 ; interrupt vector
                                    286 ;--------------------------------------------------------
                                    287 	.area HOME    (CODE)
      000000                        288 __interrupt_vect:
      000000 02 00 5E         [24]  289 	ljmp	__sdcc_gsinit_startup
                                    290 ;--------------------------------------------------------
                                    291 ; global & static initialisations
                                    292 ;--------------------------------------------------------
                                    293 	.area HOME    (CODE)
                                    294 	.area GSINIT  (CODE)
                                    295 	.area GSFINAL (CODE)
                                    296 	.area GSINIT  (CODE)
                                    297 	.globl __sdcc_gsinit_startup
                                    298 	.globl __sdcc_program_startup
                                    299 	.globl __start__stack
                                    300 	.globl __mcs51_genXINIT
                                    301 	.globl __mcs51_genXRAMCLEAR
                                    302 	.globl __mcs51_genRAMCLEAR
                                    303 	.area GSFINAL (CODE)
      000009 02 00 03         [24]  304 	ljmp	__sdcc_program_startup
                                    305 ;--------------------------------------------------------
                                    306 ; Home
                                    307 ;--------------------------------------------------------
                                    308 	.area HOME    (CODE)
                                    309 	.area HOME    (CODE)
      000003                        310 __sdcc_program_startup:
      000003 02 00 4F         [24]  311 	ljmp	_main
                                    312 ;	return from main will return to caller
                                    313 ;--------------------------------------------------------
                                    314 ; code
                                    315 ;--------------------------------------------------------
                                    316 	.area CSEG    (CODE)
                                    317 ;------------------------------------------------------------
                                    318 ;Allocation info for local variables in function 'Producer'
                                    319 ;------------------------------------------------------------
                                    320 ;	testcoop.c:25: void Producer(void)
                                    321 ;	-----------------------------------------
                                    322 ;	 function Producer
                                    323 ;	-----------------------------------------
      00000C                        324 _Producer:
                           000007   325 	ar7 = 0x07
                           000006   326 	ar6 = 0x06
                           000005   327 	ar5 = 0x05
                           000004   328 	ar4 = 0x04
                           000003   329 	ar3 = 0x03
                           000002   330 	ar2 = 0x02
                           000001   331 	ar1 = 0x01
                           000000   332 	ar0 = 0x00
                                    333 ;	testcoop.c:32: sharedMemoryBuffer = 'A';
      00000C 75 2E 41         [24]  334 	mov	_sharedMemoryBuffer,#0x41
                                    335 ;	testcoop.c:33: dataAvailable = true;
      00000F 75 2F 01         [24]  336 	mov	_dataAvailable,#0x01
                                    337 ;	testcoop.c:34: while (1){
      000012                        338 00108$:
                                    339 ;	testcoop.c:41: if(dataAvailable){
      000012 E5 2F            [12]  340 	mov	a,_dataAvailable
      000014 60 05            [24]  341 	jz	00105$
                                    342 ;	testcoop.c:42: ThreadYield();
      000016 12 01 2A         [24]  343 	lcall	_ThreadYield
      000019 80 F7            [24]  344 	sjmp	00108$
      00001B                        345 00105$:
                                    346 ;	testcoop.c:45: dataAvailable = true;
      00001B 75 2F 01         [24]  347 	mov	_dataAvailable,#0x01
                                    348 ;	testcoop.c:47: if(sharedMemoryBuffer >= 'Z'){
      00001E 74 A6            [12]  349 	mov	a,#0x100 - 0x5a
      000020 25 2E            [12]  350 	add	a,_sharedMemoryBuffer
      000022 50 05            [24]  351 	jnc	00102$
                                    352 ;	testcoop.c:48: sharedMemoryBuffer = 'A';
      000024 75 2E 41         [24]  353 	mov	_sharedMemoryBuffer,#0x41
      000027 80 E9            [24]  354 	sjmp	00108$
      000029                        355 00102$:
                                    356 ;	testcoop.c:51: sharedMemoryBuffer++;
      000029 E5 2E            [12]  357 	mov	a,_sharedMemoryBuffer
      00002B 04               [12]  358 	inc	a
      00002C F5 2E            [12]  359 	mov	_sharedMemoryBuffer,a
                                    360 ;	testcoop.c:58: }
      00002E 80 E2            [24]  361 	sjmp	00108$
                                    362 ;------------------------------------------------------------
                                    363 ;Allocation info for local variables in function 'Consumer'
                                    364 ;------------------------------------------------------------
                                    365 ;	testcoop.c:65: void Consumer(void){
                                    366 ;	-----------------------------------------
                                    367 ;	 function Consumer
                                    368 ;	-----------------------------------------
      000030                        369 _Consumer:
                                    370 ;	testcoop.c:68: TMOD = 0x20;
      000030 75 89 20         [24]  371 	mov	_TMOD,#0x20
                                    372 ;	testcoop.c:69: TH1 = (char)-6;
      000033 75 8D FA         [24]  373 	mov	_TH1,#0xfa
                                    374 ;	testcoop.c:70: SCON = 0x50;
      000036 75 98 50         [24]  375 	mov	_SCON,#0x50
                                    376 ;	testcoop.c:71: TR1 = 1;
                                    377 ;	assignBit
      000039 D2 8E            [12]  378 	setb	_TR1
                                    379 ;	testcoop.c:72: while (1){
      00003B                        380 00107$:
                                    381 ;	testcoop.c:79: if(dataAvailable){
      00003B E5 2F            [12]  382 	mov	a,_dataAvailable
      00003D 60 0B            [24]  383 	jz	00105$
                                    384 ;	testcoop.c:80: dataAvailable = false;
      00003F 75 2F 00         [24]  385 	mov	_dataAvailable,#0x00
                                    386 ;	testcoop.c:81: SBUF = sharedMemoryBuffer;
      000042 85 2E 99         [24]  387 	mov	_SBUF,_sharedMemoryBuffer
                                    388 ;	testcoop.c:82: while(!TI){}
      000045                        389 00101$:
                                    390 ;	testcoop.c:83: TI = 0;
                                    391 ;	assignBit
      000045 10 99 02         [24]  392 	jbc	_TI,00128$
      000048 80 FB            [24]  393 	sjmp	00101$
      00004A                        394 00128$:
      00004A                        395 00105$:
                                    396 ;	testcoop.c:88: ThreadYield();
      00004A 12 01 2A         [24]  397 	lcall	_ThreadYield
                                    398 ;	testcoop.c:90: }
      00004D 80 EC            [24]  399 	sjmp	00107$
                                    400 ;------------------------------------------------------------
                                    401 ;Allocation info for local variables in function 'main'
                                    402 ;------------------------------------------------------------
                                    403 ;p                         Allocated to registers 
                                    404 ;------------------------------------------------------------
                                    405 ;	testcoop.c:97: void main(void)
                                    406 ;	-----------------------------------------
                                    407 ;	 function main
                                    408 ;	-----------------------------------------
      00004F                        409 _main:
                                    410 ;	testcoop.c:105: sharedMemoryBuffer = 'A';
      00004F 75 2E 41         [24]  411 	mov	_sharedMemoryBuffer,#0x41
                                    412 ;	testcoop.c:106: dataAvailable = false;
      000052 75 2F 00         [24]  413 	mov	_dataAvailable,#0x00
                                    414 ;	testcoop.c:109: ThreadCreate(Producer);
      000055 90 00 0C         [24]  415 	mov	dptr,#_Producer
      000058 12 00 8A         [24]  416 	lcall	_ThreadCreate
                                    417 ;	testcoop.c:112: Consumer();    
                                    418 ;	testcoop.c:113: }
      00005B 02 00 30         [24]  419 	ljmp	_Consumer
                                    420 ;------------------------------------------------------------
                                    421 ;Allocation info for local variables in function '_sdcc_gsinit_startup'
                                    422 ;------------------------------------------------------------
                                    423 ;	testcoop.c:115: void _sdcc_gsinit_startup(void)
                                    424 ;	-----------------------------------------
                                    425 ;	 function _sdcc_gsinit_startup
                                    426 ;	-----------------------------------------
      00005E                        427 __sdcc_gsinit_startup:
                                    428 ;	testcoop.c:119: __endasm;
      00005E 02 00 65         [24]  429 	ljmp	_Bootstrap
                                    430 ;	testcoop.c:120: }
      000061 22               [24]  431 	ret
                                    432 ;------------------------------------------------------------
                                    433 ;Allocation info for local variables in function '_mcs51_genRAMCLEAR'
                                    434 ;------------------------------------------------------------
                                    435 ;	testcoop.c:122: void _mcs51_genRAMCLEAR(void) {}
                                    436 ;	-----------------------------------------
                                    437 ;	 function _mcs51_genRAMCLEAR
                                    438 ;	-----------------------------------------
      000062                        439 __mcs51_genRAMCLEAR:
      000062 22               [24]  440 	ret
                                    441 ;------------------------------------------------------------
                                    442 ;Allocation info for local variables in function '_mcs51_genXINIT'
                                    443 ;------------------------------------------------------------
                                    444 ;	testcoop.c:123: void _mcs51_genXINIT(void) {}
                                    445 ;	-----------------------------------------
                                    446 ;	 function _mcs51_genXINIT
                                    447 ;	-----------------------------------------
      000063                        448 __mcs51_genXINIT:
      000063 22               [24]  449 	ret
                                    450 ;------------------------------------------------------------
                                    451 ;Allocation info for local variables in function '_mcs51_genXRAMCLEAR'
                                    452 ;------------------------------------------------------------
                                    453 ;	testcoop.c:124: void _mcs51_genXRAMCLEAR(void) {}
                                    454 ;	-----------------------------------------
                                    455 ;	 function _mcs51_genXRAMCLEAR
                                    456 ;	-----------------------------------------
      000064                        457 __mcs51_genXRAMCLEAR:
      000064 22               [24]  458 	ret
                                    459 	.area CSEG    (CODE)
                                    460 	.area CONST   (CODE)
                                    461 	.area XINIT   (CODE)
                                    462 	.area CABS    (ABS,CODE)
