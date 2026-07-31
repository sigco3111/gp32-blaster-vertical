
//@@ Include - Core
//-----------------------------------------------------------------------------
#include "gpstdlib.h"
#include "gpstdio.h"

#include "gpDisplay.h"
#include "gpInput.h"
#include "gpPCM.h"
#include "gpOSD.h"



//@@ Include - Game
//-----------------------------------------------------------------------------
#include "GameDefines.h"
#include "GameIntro.h"



//@@ Global Vars
//-----------------------------------------------------------------------------
extern stGPDISPLAY		Display;
extern stGPINPUT		Input;
extern stGPOSD			Osd;
extern int				game_state;


extern stGPPCM			g_sndBgm;
extern stGPPCM			g_sndEfx;
extern stGPSYSTIMER		g_timer;




//@@ Vars - Only this .c file
//-----------------------------------------------------------------------------
stDIB	picLogo;
stDIB	picIntroList[ INTRO_PIC_LIST ];



//##@@
//-----------------------------------------------------------------------------
void Intro_Load()
{
	int i=0;

	// title pic
	DIB_Create    ( &picLogo );
	DIB_LoadFile  ( &picLogo, "title.bmp" );


	// intro pic
	for( i=0; i<INTRO_PIC_LIST; i++ )
		DIB_Create( &picIntroList[i] );

	DIB_LoadFile( &picIntroList[ 0], "intro01.bmp" );
	DIB_LoadFile( &picIntroList[ 1], "intro02.bmp" );
	DIB_LoadFile( &picIntroList[ 2], "intro03.bmp" );
	DIB_LoadFile( &picIntroList[ 3], "intro04.bmp" );
	DIB_LoadFile( &picIntroList[ 4], "intro05.bmp" );
	DIB_LoadFile( &picIntroList[ 5], "intro06.bmp" );
	DIB_LoadFile( &picIntroList[ 6], "intro07.bmp" );
	DIB_LoadFile( &picIntroList[ 7], "intro08.bmp" );
	DIB_LoadFile( &picIntroList[ 8], "intro09.bmp" );
	DIB_LoadFile( &picIntroList[ 9], "intro10.bmp" );
	DIB_LoadFile( &picIntroList[10], "intro11.bmp" );
	DIB_LoadFile( &picIntroList[11], "intro12.bmp" );
	DIB_LoadFile( &picIntroList[12], "intro13.bmp" );
	DIB_LoadFile( &picIntroList[13], "intro14.bmp" );
	DIB_LoadFile( &picIntroList[14], "intro15.bmp" );
	DIB_LoadFile( &picIntroList[15], "intro16.bmp" );
	DIB_LoadFile( &picIntroList[16], "intro17.bmp" );
	DIB_LoadFile( &picIntroList[17], "intro18.bmp" );

	gp_str_func.memcpy( &picIntroList[18], &picIntroList[16], sizeof(stDIB) );
	gp_str_func.memcpy( &picIntroList[19], &picIntroList[17], sizeof(stDIB) );

	gp_str_func.memcpy( &picIntroList[20], &picIntroList[16], sizeof(stDIB) );
	gp_str_func.memcpy( &picIntroList[21], &picIntroList[17], sizeof(stDIB) );

	gp_str_func.memcpy( &picIntroList[22], &picIntroList[16], sizeof(stDIB) );
	gp_str_func.memcpy( &picIntroList[23], &picIntroList[17], sizeof(stDIB) );

	gp_str_func.memcpy( &picIntroList[24], &picIntroList[16], sizeof(stDIB) );
	gp_str_func.memcpy( &picIntroList[25], &picIntroList[17], sizeof(stDIB) );

	gp_str_func.memcpy( &picIntroList[26], &picIntroList[16], sizeof(stDIB) );
	gp_str_func.memcpy( &picIntroList[27], &picIntroList[17], sizeof(stDIB) );

	gp_str_func.memcpy( &picIntroList[28], &picIntroList[16], sizeof(stDIB) );
	gp_str_func.memcpy( &picIntroList[29], &picIntroList[17], sizeof(stDIB) );


	// intro bgm
	GPCM_LoadSef( &g_sndBgm, "introbgm.sef" );

}// end of Intro_Load()


//@@
//-----------------------------------------------------------------------------
void Intro_Unload(void)
{
	int i=0;

	// title pic
	DIB_Delete( &picLogo );

	// intro pic
	for( i=0; i<INTRO_PIC_ANI; i++ )
		DIB_Delete( &picIntroList[i] );

	for( i=INTRO_PIC_ANI; i<INTRO_PIC_LIST; i++ )
		DIB_InitMember( &picIntroList[i] );

	// intro bgm
	GPCM_Stop( &g_sndBgm );
	GPCM_Delete( &g_sndBgm );

	//GPCM_StopAll();

}// end of Intro_Shutdown()


//@@
//-----------------------------------------------------------------------------
void Intro_Logo_Init()
{
	GDP_GetPalEntryDIB8( &picLogo, Display.m_gpe );
	GDP_Init( &Display, Display.m_gpe );

	GST_Start( &g_timer, INTRO_LOGO_TIMEOUT );

}// end of Intro_Logo_Init()

//@@
//-----------------------------------------------------------------------------
int Intro_Logo_Loop()
{

	// 일정 시간이 되면 다른 프로세스로 이동
	TIMER_BEGIN( g_timer )
		return FALSE;
	TIMER_END( g_timer )

	// Logo 그림 찍기
	GDS_DIBDraw8( &picLogo,  0,0,  Display.m_pGDSBack,  0,0,  0,0 );

	// Flip
	GOSD_Show( &Osd, Display.m_pGDSBack );
	GD_Flip( &Display );


	return TRUE;
}// end of Intro_Logo_Loop()


//@@
//-----------------------------------------------------------------------------
void Intro_Main_Init()
{
	GDP_Delete( &Display.m_hGP );

	GDP_GetPalEntryDIB8( &picIntroList[0], Display.m_gpe );
	GDP_Init( &Display, Display.m_gpe );
	GST_Start( &g_timer, INTRO_ANI_TIME );

// all-done
	GPCM_Play( &g_sndBgm, 1 );

}// end of Intro_Main_Init()


//@@
//-----------------------------------------------------------------------------
int Intro_Main_Loop()
{
	static int nFrameNum   = 0;
	static int nIntroCount = 0;


	if( GI_KeyDownEx( &Input, GIK_START ) )
		return 3;


	// x회 반복
	if( nIntroCount >= INTRO_ANI_REPEAT )
	{
		nFrameNum   = 0;
		nIntroCount = 0;
		GPCM_StopAll();
		return 2;
	}
	

	GDS_DIBDraw8( &picIntroList[nFrameNum],  0,0,  
				  Display.m_pGDSBack,  0,0,  
				  0,0 );


	TIMER_BEGIN( g_timer )

		nFrameNum++;
		if( nFrameNum == INTRO_PIC_LIST )
		{
			nIntroCount++;
			nFrameNum %= INTRO_PIC_LIST;
		}

	TIMER_END( g_timer )


	// Flip
	GOSD_Show( &Osd, Display.m_pGDSBack );
	GD_Flip( &Display );

	return 1;
}// end of Intro_Main_Loop()

