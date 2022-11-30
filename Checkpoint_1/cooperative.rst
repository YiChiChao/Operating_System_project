                                      1 ;--------------------------------------------------------
                                      2 ; File Created by SDCC : free open source ANSI-C Compiler
                                      3 ; Version 4.2.0 #13081 (MINGW64)
                                      4 ;--------------------------------------------------------
                                      5 	.module cooperative
                                      6 	.optsdcc -mmcs51 --model-small
                                      7 	
                                      8 ;--------------------------------------------------------
                                      9 ; Public variables in this module
                                     10 ;--------------------------------------------------------
                                     11 	.globl _Bootstrap
                                     12 	.globl _main
                                     13 	.globl _CY
                                     14 	.globl _AC
                                     15 	.globl _F0
                                     16 	.globl _RS1
                                     17 	.globl _RS0
                                     18 	.globl _OV
                                     19 	.globl _F1
                                     20 	.globl _P
                                     21 	.globl _PS
                                     22 	.globl _PT1
                                     23 	.globl _PX1
                                     24 	.globl _PT0
                                     25 	.globl _PX0
                                     26 	.globl _RD
                                     27 	.globl _WR
                                     28 	.globl _T1
                                     29 	.globl _T0
                                     30 	.globl _INT1
                                     31 	.globl _INT0
                                     32 	.globl _TXD
                                     33 	.globl _RXD
                                     34 	.globl _P3_7
                                     35 	.globl _P3_6
                                     36 	.globl _P3_5
                                     37 	.globl _P3_4
                                     38 	.globl _P3_3
                                     39 	.globl _P3_2
                                     40 	.globl _P3_1
                                     41 	.globl _P3_0
                                     42 	.globl _EA
                                     43 	.globl _ES
                                     44 	.globl _ET1
                                     45 	.globl _EX1
                                     46 	.globl _ET0
                                     47 	.globl _EX0
                                     48 	.globl _P2_7
                                     49 	.globl _P2_6
                                     50 	.globl _P2_5
                                     51 	.globl _P2_4
                                     52 	.globl _P2_3
                                     53 	.globl _P2_2
                                     54 	.globl _P2_1
                                     55 	.globl _P2_0
                                     56 	.globl _SM0
                                     57 	.globl _SM1
                                     58 	.globl _SM2
                                     59 	.globl _REN
                                     60 	.globl _TB8
                                     61 	.globl _RB8
                                     62 	.globl _TI
                                     63 	.globl _RI
                                     64 	.globl _P1_7
                                     65 	.globl _P1_6
                                     66 	.globl _P1_5
                                     67 	.globl _P1_4
                                     68 	.globl _P1_3
                                     69 	.globl _P1_2
                                     70 	.globl _P1_1
                                     71 	.globl _P1_0
                                     72 	.globl _TF1
                                     73 	.globl _TR1
                                     74 	.globl _TF0
                                     75 	.globl _TR0
                                     76 	.globl _IE1
                                     77 	.globl _IT1
                                     78 	.globl _IE0
                                     79 	.globl _IT0
                                     80 	.globl _P0_7
                                     81 	.globl _P0_6
                                     82 	.globl _P0_5
                                     83 	.globl _P0_4
                                     84 	.globl _P0_3
                                     85 	.globl _P0_2
                                     86 	.globl _P0_1
                                     87 	.globl _P0_0
                                     88 	.globl _B
                                     89 	.globl _ACC
                                     90 	.globl _PSW
                                     91 	.globl _IP
                                     92 	.globl _P3
                                     93 	.globl _IE
                                     94 	.globl _P2
                                     95 	.globl _SBUF
                                     96 	.globl _SCON
                                     97 	.globl _P1
                                     98 	.globl _TH1
                                     99 	.globl _TH0
                                    100 	.globl _TL1
                                    101 	.globl _TL0
                                    102 	.globl _TMOD
                                    103 	.globl _TCON
                                    104 	.globl _PCON
                                    105 	.globl _DPH
                                    106 	.globl _DPL
                                    107 	.globl _SP
                                    108 	.globl _P0
                                    109 	.globl _countThread
                                    110 	.globl _returnThreadID
                                    111 	.globl _temp_SP
                                    112 	.globl _savedSP
                                    113 	.globl _current_ThreadID
                                    114 	.globl _thread_bitmap
                                    115 	.globl _ThreadCreate
                                    116 	.globl _ThreadYield
                                    117 	.globl _ThreadExit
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
                           000030   233 _thread_bitmap	=	0x0030
                           000031   234 _current_ThreadID	=	0x0031
                           000032   235 _savedSP	=	0x0032
                           000021   236 _temp_SP	=	0x0021
                           000022   237 _returnThreadID	=	0x0022
                                    238 ;--------------------------------------------------------
                                    239 ; overlayable items in internal ram
                                    240 ;--------------------------------------------------------
                                    241 	.area	OSEG    (OVR,DATA)
                                    242 ;--------------------------------------------------------
                                    243 ; indirectly addressable internal ram data
                                    244 ;--------------------------------------------------------
                                    245 	.area ISEG    (DATA)
                                    246 ;--------------------------------------------------------
                                    247 ; absolute internal ram data
                                    248 ;--------------------------------------------------------
                                    249 	.area IABS    (ABS,DATA)
      000020                        250 	.org 0x0020
      000020                        251 _countThread::
      000020                        252 	.ds 1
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
                                    285 ; global & static initialisations
                                    286 ;--------------------------------------------------------
                                    287 	.area HOME    (CODE)
                                    288 	.area GSINIT  (CODE)
                                    289 	.area GSFINAL (CODE)
                                    290 	.area GSINIT  (CODE)
                                    291 ;	cooperative.c:19: __data __at (0x20) char countThread = 0;
      000006 75 20 00         [24]  292 	mov	_countThread,#0x00
                                    293 ;--------------------------------------------------------
                                    294 ; Home
                                    295 ;--------------------------------------------------------
                                    296 	.area HOME    (CODE)
                                    297 	.area HOME    (CODE)
                                    298 ;--------------------------------------------------------
                                    299 ; code
                                    300 ;--------------------------------------------------------
                                    301 	.area CSEG    (CODE)
                                    302 ;------------------------------------------------------------
                                    303 ;Allocation info for local variables in function 'Bootstrap'
                                    304 ;------------------------------------------------------------
                                    305 ;	cooperative.c:92: void Bootstrap(void)
                                    306 ;	-----------------------------------------
                                    307 ;	 function Bootstrap
                                    308 ;	-----------------------------------------
      000065                        309 _Bootstrap:
                           000007   310 	ar7 = 0x07
                           000006   311 	ar6 = 0x06
                           000005   312 	ar5 = 0x05
                           000004   313 	ar4 = 0x04
                           000003   314 	ar3 = 0x03
                           000002   315 	ar2 = 0x02
                           000001   316 	ar1 = 0x01
                           000000   317 	ar0 = 0x00
                                    318 ;	cooperative.c:106: countThread = 0;
      000065 75 20 00         [24]  319 	mov	_countThread,#0x00
                                    320 ;	cooperative.c:107: thread_bitmap = 0x00;                   //initialize thread mgr vars
      000068 75 30 00         [24]  321 	mov	_thread_bitmap,#0x00
                                    322 ;	cooperative.c:108: current_ThreadID = ThreadCreate(main);  //create thread for main and set current threadID
      00006B 90 00 4F         [24]  323 	mov	dptr,#_main
      00006E 12 00 8A         [24]  324 	lcall	_ThreadCreate
      000071 85 82 31         [24]  325 	mov	_current_ThreadID,dpl
                                    326 ;	cooperative.c:109: RESTORESTATE;                           //restore
      000074 88 F0            [24]  327 	MOV B, r0 
      000076 74 32            [12]  328 	MOV A, #_savedSP 
      000078 25 31            [12]  329 	ADD A, _current_ThreadID 
      00007A F8               [12]  330 	MOV r0, a 
      00007B 86 81            [24]  331 	MOV _SP, @r0 
      00007D A8 F0            [24]  332 	MOV r0, B 
      00007F D0 D0            [24]  333 	POP PSW 
      000081 D0 82            [24]  334 	POP DPL 
      000083 D0 83            [24]  335 	POP DPH 
      000085 D0 F0            [24]  336 	POP B 
      000087 D0 E0            [24]  337 	POP ACC 
                                    338 ;	cooperative.c:110: }
      000089 22               [24]  339 	ret
                                    340 ;------------------------------------------------------------
                                    341 ;Allocation info for local variables in function 'ThreadCreate'
                                    342 ;------------------------------------------------------------
                                    343 ;fp                        Allocated to registers 
                                    344 ;------------------------------------------------------------
                                    345 ;	cooperative.c:118: ThreadID ThreadCreate(FunctionPtr fp)
                                    346 ;	-----------------------------------------
                                    347 ;	 function ThreadCreate
                                    348 ;	-----------------------------------------
      00008A                        349 _ThreadCreate:
                                    350 ;	cooperative.c:165: if(countThread == MAXTHREADS){ //0000 1111
      00008A 74 04            [12]  351 	mov	a,#0x04
      00008C B5 20 04         [24]  352 	cjne	a,_countThread,00111$
                                    353 ;	cooperative.c:166: return -1;
      00008F 75 82 FF         [24]  354 	mov	dpl,#0xff
      000092 22               [24]  355 	ret
      000093                        356 00111$:
                                    357 ;	cooperative.c:169: temp_SP = SP; //since the sp would change when creating new thread
      000093 85 81 21         [24]  358 	mov	_temp_SP,_SP
                                    359 ;	cooperative.c:171: if(countThread == 0){ //0000 0000
      000096 E5 20            [12]  360 	mov	a,_countThread
      000098 70 13            [24]  361 	jnz	00108$
                                    362 ;	cooperative.c:172: countThread++;
      00009A E5 20            [12]  363 	mov	a,_countThread
      00009C 04               [12]  364 	inc	a
      00009D F5 20            [12]  365 	mov	_countThread,a
                                    366 ;	cooperative.c:173: returnThreadID = 0;
      00009F 75 22 00         [24]  367 	mov	_returnThreadID,#0x00
                                    368 ;	cooperative.c:174: savedSP[0] = 0x3F;
      0000A2 75 32 3F         [24]  369 	mov	_savedSP,#0x3f
                                    370 ;	cooperative.c:176: SP = 0x3F;
      0000A5 75 81 3F         [24]  371 	mov	_SP,#0x3f
                                    372 ;	cooperative.c:179: __endasm;
      0000A8 75 D0 00         [24]  373 	MOV	PSW, #0X00
      0000AB 80 41            [24]  374 	sjmp	00109$
      0000AD                        375 00108$:
                                    376 ;	cooperative.c:181: else if(countThread == 1){ //0000 0010
      0000AD 74 01            [12]  377 	mov	a,#0x01
      0000AF B5 20 13         [24]  378 	cjne	a,_countThread,00105$
                                    379 ;	cooperative.c:182: countThread++;
      0000B2 E5 20            [12]  380 	mov	a,_countThread
      0000B4 04               [12]  381 	inc	a
      0000B5 F5 20            [12]  382 	mov	_countThread,a
                                    383 ;	cooperative.c:183: returnThreadID = 1;
      0000B7 75 22 01         [24]  384 	mov	_returnThreadID,#0x01
                                    385 ;	cooperative.c:184: savedSP[1] = 0x4F;
      0000BA 75 33 4F         [24]  386 	mov	(_savedSP + 0x0001),#0x4f
                                    387 ;	cooperative.c:185: SP = 0x4F;
      0000BD 75 81 4F         [24]  388 	mov	_SP,#0x4f
                                    389 ;	cooperative.c:188: __endasm;
      0000C0 75 D0 08         [24]  390 	MOV	PSW, #0X08
      0000C3 80 29            [24]  391 	sjmp	00109$
      0000C5                        392 00105$:
                                    393 ;	cooperative.c:190: else if(countThread == 2){// 0000 0100
      0000C5 74 02            [12]  394 	mov	a,#0x02
      0000C7 B5 20 13         [24]  395 	cjne	a,_countThread,00102$
                                    396 ;	cooperative.c:191: countThread++;
      0000CA E5 20            [12]  397 	mov	a,_countThread
      0000CC 04               [12]  398 	inc	a
      0000CD F5 20            [12]  399 	mov	_countThread,a
                                    400 ;	cooperative.c:192: returnThreadID = 2;
      0000CF 75 22 02         [24]  401 	mov	_returnThreadID,#0x02
                                    402 ;	cooperative.c:193: savedSP[2] = 0x5F;
      0000D2 75 34 5F         [24]  403 	mov	(_savedSP + 0x0002),#0x5f
                                    404 ;	cooperative.c:194: SP = 0x5F;
      0000D5 75 81 5F         [24]  405 	mov	_SP,#0x5f
                                    406 ;	cooperative.c:197: __endasm;
      0000D8 75 D0 10         [24]  407 	MOV	PSW, #0X10
      0000DB 80 11            [24]  408 	sjmp	00109$
      0000DD                        409 00102$:
                                    410 ;	cooperative.c:200: countThread++;
      0000DD E5 20            [12]  411 	mov	a,_countThread
      0000DF 04               [12]  412 	inc	a
      0000E0 F5 20            [12]  413 	mov	_countThread,a
                                    414 ;	cooperative.c:201: returnThreadID = 3;
      0000E2 75 22 03         [24]  415 	mov	_returnThreadID,#0x03
                                    416 ;	cooperative.c:202: savedSP[3] = 0x6F;
      0000E5 75 35 6F         [24]  417 	mov	(_savedSP + 0x0003),#0x6f
                                    418 ;	cooperative.c:203: SP = 0x6F; 
      0000E8 75 81 6F         [24]  419 	mov	_SP,#0x6f
                                    420 ;	cooperative.c:206: __endasm;
      0000EB 75 D0 18         [24]  421 	MOV	PSW, #0X18
      0000EE                        422 00109$:
                                    423 ;	cooperative.c:209: thread_bitmap += (1 << returnThreadID);
      0000EE AF 22            [24]  424 	mov	r7,_returnThreadID
      0000F0 8F F0            [24]  425 	mov	b,r7
      0000F2 05 F0            [12]  426 	inc	b
      0000F4 74 01            [12]  427 	mov	a,#0x01
      0000F6 80 02            [24]  428 	sjmp	00140$
      0000F8                        429 00138$:
      0000F8 25 E0            [12]  430 	add	a,acc
      0000FA                        431 00140$:
      0000FA D5 F0 FB         [24]  432 	djnz	b,00138$
      0000FD FF               [12]  433 	mov	r7,a
      0000FE AE 30            [24]  434 	mov	r6,_thread_bitmap
      000100 2E               [12]  435 	add	a,r6
      000101 F5 30            [12]  436 	mov	_thread_bitmap,a
                                    437 ;	cooperative.c:222: __endasm;
      000103 C0 82            [24]  438 	PUSH	DPL
      000105 C0 83            [24]  439 	PUSH	DPH
      000107 E5 00            [12]  440 	MOV	A, 0X00
      000109 85 00 F0         [24]  441 	MOV	B, 0X00
      00010C 85 00 82         [24]  442 	MOV	DPL, 0X00
      00010F 85 00 83         [24]  443 	MOV	DPH, 0X00
      000112 C0 E0            [24]  444 	PUSH	ACC
      000114 C0 F0            [24]  445 	PUSH	B
      000116 C0 82            [24]  446 	PUSH	DPL
      000118 C0 83            [24]  447 	PUSH	DPH
      00011A C0 D0            [24]  448 	PUSH	PSW
                                    449 ;	cooperative.c:224: savedSP[returnThreadID] = SP;
      00011C E5 22            [12]  450 	mov	a,_returnThreadID
      00011E 24 32            [12]  451 	add	a,#_savedSP
      000120 F8               [12]  452 	mov	r0,a
      000121 A6 81            [24]  453 	mov	@r0,_SP
                                    454 ;	cooperative.c:225: SP = temp_SP;
      000123 85 21 81         [24]  455 	mov	_SP,_temp_SP
                                    456 ;	cooperative.c:227: return returnThreadID;
      000126 85 22 82         [24]  457 	mov	dpl,_returnThreadID
                                    458 ;	cooperative.c:228: }
      000129 22               [24]  459 	ret
                                    460 ;------------------------------------------------------------
                                    461 ;Allocation info for local variables in function 'ThreadYield'
                                    462 ;------------------------------------------------------------
                                    463 ;	cooperative.c:238: void ThreadYield(void){
                                    464 ;	-----------------------------------------
                                    465 ;	 function ThreadYield
                                    466 ;	-----------------------------------------
      00012A                        467 _ThreadYield:
                                    468 ;	cooperative.c:239: SAVESTATE;
      00012A C0 E0            [24]  469 	PUSH ACC 
      00012C C0 F0            [24]  470 	PUSH B 
      00012E C0 82            [24]  471 	PUSH DPL 
      000130 C0 83            [24]  472 	PUSH DPH 
      000132 C0 D0            [24]  473 	PUSH PSW 
      000134 88 F0            [24]  474 	MOV B, r0 
      000136 74 32            [12]  475 	MOV A, #_savedSP 
      000138 25 31            [12]  476 	ADD A, _current_ThreadID 
      00013A F8               [12]  477 	MOV r0, A 
      00013B A6 81            [24]  478 	MOV @r0, _SP 
      00013D A8 F0            [24]  479 	MOV r0, B 
                                    480 ;	cooperative.c:243: __endasm ; 
      00013F 88 82            [24]  481 	MOV	DPL, r0
      000141 89 83            [24]  482 	MOV	DPH, r1
                                    483 ;	cooperative.c:245: do
      000143                        484 00123$:
                                    485 ;	cooperative.c:257: current_ThreadID++;
      000143 E5 31            [12]  486 	mov	a,_current_ThreadID
      000145 04               [12]  487 	inc	a
      000146 F5 31            [12]  488 	mov	_current_ThreadID,a
                                    489 ;	cooperative.c:258: if(current_ThreadID >= 4) current_ThreadID = 0;
      000148 74 FC            [12]  490 	mov	a,#0x100 - 0x04
      00014A 25 31            [12]  491 	add	a,_current_ThreadID
      00014C 50 03            [24]  492 	jnc	00102$
      00014E 75 31 00         [24]  493 	mov	_current_ThreadID,#0x00
      000151                        494 00102$:
                                    495 ;	cooperative.c:259: if(current_ThreadID == 0){
      000151 E5 31            [12]  496 	mov	a,_current_ThreadID
      000153 70 13            [24]  497 	jnz	00107$
                                    498 ;	cooperative.c:260: if((thread_bitmap >> current_ThreadID) & 1) break;
      000155 85 31 F0         [24]  499 	mov	b,_current_ThreadID
      000158 05 F0            [12]  500 	inc	b
      00015A E5 30            [12]  501 	mov	a,_thread_bitmap
      00015C 80 02            [24]  502 	sjmp	00167$
      00015E                        503 00166$:
      00015E C3               [12]  504 	clr	c
      00015F 13               [12]  505 	rrc	a
      000160                        506 00167$:
      000160 D5 F0 FB         [24]  507 	djnz	b,00166$
      000163 30 E0 DD         [24]  508 	jnb	acc.0,00123$
                                    509 ;	cooperative.c:261: else continue;
      000166 80 46            [24]  510 	sjmp	00125$
      000168                        511 00107$:
                                    512 ;	cooperative.c:263: if(current_ThreadID == 1){
      000168 74 01            [12]  513 	mov	a,#0x01
      00016A B5 31 13         [24]  514 	cjne	a,_current_ThreadID,00112$
                                    515 ;	cooperative.c:264: if((thread_bitmap >> current_ThreadID) & 1) break;
      00016D 85 31 F0         [24]  516 	mov	b,_current_ThreadID
      000170 05 F0            [12]  517 	inc	b
      000172 E5 30            [12]  518 	mov	a,_thread_bitmap
      000174 80 02            [24]  519 	sjmp	00172$
      000176                        520 00171$:
      000176 C3               [12]  521 	clr	c
      000177 13               [12]  522 	rrc	a
      000178                        523 00172$:
      000178 D5 F0 FB         [24]  524 	djnz	b,00171$
      00017B 30 E0 C5         [24]  525 	jnb	acc.0,00123$
                                    526 ;	cooperative.c:265: else continue;
      00017E 80 2E            [24]  527 	sjmp	00125$
      000180                        528 00112$:
                                    529 ;	cooperative.c:267: if(current_ThreadID == 2){
      000180 74 02            [12]  530 	mov	a,#0x02
      000182 B5 31 13         [24]  531 	cjne	a,_current_ThreadID,00117$
                                    532 ;	cooperative.c:268: if((thread_bitmap >> current_ThreadID) & 1) break;
      000185 85 31 F0         [24]  533 	mov	b,_current_ThreadID
      000188 05 F0            [12]  534 	inc	b
      00018A E5 30            [12]  535 	mov	a,_thread_bitmap
      00018C 80 02            [24]  536 	sjmp	00177$
      00018E                        537 00176$:
      00018E C3               [12]  538 	clr	c
      00018F 13               [12]  539 	rrc	a
      000190                        540 00177$:
      000190 D5 F0 FB         [24]  541 	djnz	b,00176$
      000193 30 E0 AD         [24]  542 	jnb	acc.0,00123$
                                    543 ;	cooperative.c:269: else continue;
      000196 80 16            [24]  544 	sjmp	00125$
      000198                        545 00117$:
                                    546 ;	cooperative.c:271: if(current_ThreadID == 3){
      000198 74 03            [12]  547 	mov	a,#0x03
      00019A B5 31 A6         [24]  548 	cjne	a,_current_ThreadID,00123$
                                    549 ;	cooperative.c:272: if((thread_bitmap >> current_ThreadID) & 1) break;
      00019D 85 31 F0         [24]  550 	mov	b,_current_ThreadID
      0001A0 05 F0            [12]  551 	inc	b
      0001A2 E5 30            [12]  552 	mov	a,_thread_bitmap
      0001A4 80 02            [24]  553 	sjmp	00182$
      0001A6                        554 00181$:
      0001A6 C3               [12]  555 	clr	c
      0001A7 13               [12]  556 	rrc	a
      0001A8                        557 00182$:
      0001A8 D5 F0 FB         [24]  558 	djnz	b,00181$
      0001AB 30 E0 95         [24]  559 	jnb	acc.0,00123$
                                    560 ;	cooperative.c:275: } while (1);
      0001AE                        561 00125$:
                                    562 ;	cooperative.c:279: __endasm ; 
      0001AE A8 82            [24]  563 	MOV	r0, DPL
      0001B0 A9 83            [24]  564 	MOV	r1, DPH
                                    565 ;	cooperative.c:280: RESTORESTATE;
      0001B2 88 F0            [24]  566 	MOV B, r0 
      0001B4 74 32            [12]  567 	MOV A, #_savedSP 
      0001B6 25 31            [12]  568 	ADD A, _current_ThreadID 
      0001B8 F8               [12]  569 	MOV r0, a 
      0001B9 86 81            [24]  570 	MOV _SP, @r0 
      0001BB A8 F0            [24]  571 	MOV r0, B 
      0001BD D0 D0            [24]  572 	POP PSW 
      0001BF D0 82            [24]  573 	POP DPL 
      0001C1 D0 83            [24]  574 	POP DPH 
      0001C3 D0 F0            [24]  575 	POP B 
      0001C5 D0 E0            [24]  576 	POP ACC 
                                    577 ;	cooperative.c:281: }
      0001C7 22               [24]  578 	ret
                                    579 ;------------------------------------------------------------
                                    580 ;Allocation info for local variables in function 'ThreadExit'
                                    581 ;------------------------------------------------------------
                                    582 ;	cooperative.c:288: void ThreadExit(void)
                                    583 ;	-----------------------------------------
                                    584 ;	 function ThreadExit
                                    585 ;	-----------------------------------------
      0001C8                        586 _ThreadExit:
                                    587 ;	cooperative.c:298: RESTORESTATE;
      0001C8 88 F0            [24]  588 	MOV B, r0 
      0001CA 74 32            [12]  589 	MOV A, #_savedSP 
      0001CC 25 31            [12]  590 	ADD A, _current_ThreadID 
      0001CE F8               [12]  591 	MOV r0, a 
      0001CF 86 81            [24]  592 	MOV _SP, @r0 
      0001D1 A8 F0            [24]  593 	MOV r0, B 
      0001D3 D0 D0            [24]  594 	POP PSW 
      0001D5 D0 82            [24]  595 	POP DPL 
      0001D7 D0 83            [24]  596 	POP DPH 
      0001D9 D0 F0            [24]  597 	POP B 
      0001DB D0 E0            [24]  598 	POP ACC 
                                    599 ;	cooperative.c:299: }
      0001DD 22               [24]  600 	ret
                                    601 	.area CSEG    (CODE)
                                    602 	.area CONST   (CODE)
                                    603 	.area XINIT   (CODE)
                                    604 	.area CABS    (ABS,CODE)
