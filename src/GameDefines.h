
#ifndef __GAME_DEFINES_H__
#define __GAME_DEFINES_H__



#define STAGE_PLAY 1
#define STAGE_OVER 2
#define STAGE_NEXT 3



//@@ Func IDs
//-----------------------------------------------------------------------------

// Common
#define GAME_EXIT		 0

// Logo / Intro
#define INTRO_LOAD		 1
#define INTRO_LOGO_INIT	 2
#define INTRO_LOGO_LOOP	 3
#define INTRO_MAIN_INIT	 4
#define INTRO_MAIN_LOOP	 5
#define INTRO_UNLOAD	 6

// Stage 1
#define ST1_LOAD		11
#define ST1_INIT		12
#define ST1_LOOP		13
#define ST1_UNLOAD		14
#define ST1_OVER_INIT	15
#define ST1_OVER_LOOP	16

// Stage 2
#define ST2_LOAD		21
#define ST2_INIT		22
#define ST2_LOOP		23
#define ST2_UNLOAD		24
#define ST2_OVER_INIT	25
#define ST2_OVER_LOOP	26

// Stage 3
#define ST3_LOAD		31
#define ST3_INIT		32
#define ST3_LOOP		33
#define ST3_UNLOAD		34
#define ST3_OVER_INIT	35
#define ST3_OVER_LOOP	36

// Stage 4
#define ST4_LOAD		41
#define ST4_INIT		42
#define ST4_LOOP		43
#define ST4_UNLOAD		44
#define ST4_OVER_INIT	45
#define ST4_OVER_LOOP	46

// Stage 5
#define ST5_LOAD		51
#define ST5_INIT		52
#define ST5_LOOP		53
#define ST5_UNLOAD		54
#define ST5_OVER_INIT	55
#define ST5_OVER_LOOP	56

// Ending
#define END_LOAD		61
#define END_INIT		62
#define END_LOOP		63
#define END_UNLOAD		64

// End Roll
#define ENDR_LOAD		71
#define ENDR_INIT		72
#define ENDR_LOOP		73
#define ENDR_UNLOAD		74



//@@ define value
//-----------------------------------------------------------------------------
#define INTRO_PIC_LIST		30 
#define INTRO_PIC_ANI		18 

#define INTRO_LOGO_TIMEOUT	2000

#define INTRO_ANI_TIME		100
#define INTRO_ANI_REPEAT	3


#define ENDING_PIC_LIST		15
#define ENDING_ANI_TIME		400
#define ENDING_ANI_REPEAT	2


#define ENDR_SCROLL_TIME	80
#define ENDR_ANI_TIME		400
#define ENDR_PIC_LIST		5




#endif//__GAME_DEFINES_H__
