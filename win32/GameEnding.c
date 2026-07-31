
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
#include "GameEnding.h"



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
stDIB	picEndList[ ENDING_PIC_LIST ];



//##@@
//-----------------------------------------------------------------------------
void Ending_Load()
{
	int i=0;

	// intro pic
	for( i=0; i<ENDING_PIC_LIST; i++ )
		DIB_Create( &picEndList[i] );

	DIB_LoadFile( &picEndList[ 0], "end01.bmp" );
	DIB_LoadFile( &picEndList[ 1], "end02.bmp" );
	DIB_LoadFile( &picEndList[ 2], "end03.bmp" );
	DIB_LoadFile( &picEndList[ 3], "end04.bmp" );
	DIB_LoadFile( &picEndList[ 4], "end05.bmp" );
	DIB_LoadFile( &picEndList[ 5], "end06.bmp" );
	DIB_LoadFile( &picEndList[ 6], "end07.bmp" );
	DIB_LoadFile( &picEndList[ 7], "end08.bmp" );
	DIB_LoadFile( &picEndList[ 8], "end09.bmp" );
	DIB_LoadFile( &picEndList[ 9], "end10.bmp" );
	DIB_LoadFile( &picEndList[10], "end11.bmp" );
	DIB_LoadFile( &picEndList[11], "end12.bmp" );
	DIB_LoadFile( &picEndList[12], "end13.bmp" );
	DIB_LoadFile( &picEndList[13], "end14.bmp" );
	DIB_LoadFile( &picEndList[14], "end15.bmp" );
	DIB_LoadFile( &picEndList[15], "end16.bmp" );

	// ending bgm
	GPCM_LoadSef( &g_sndBgm, "endbgm.sef" );

}// end of Intro_Load()


//@@
//-----------------------------------------------------------------------------
void Ending_Unload(void)
{
	int i=0;

	// intro pic
	for( i=0; i<ENDING_PIC_LIST; i++ )
		DIB_Delete( &picEndList[i] );

	// intro bgm
	GPCM_StopAll();

	GPCM_Stop( &g_sndBgm );
	GPCM_Delete( &g_sndBgm );

}// end of Ending_Unload()



//@@
//-----------------------------------------------------------------------------
void Ending_Init()
{
	GDP_Delete( &Display.m_hGP );

	GDP_GetPalEntryDIB8( &picEndList[0], Display.m_gpe );
	GDP_Init( &Display, Display.m_gpe );

	GST_Start( &g_timer, ENDING_ANI_TIME );

// all-done
	GPCM_Play( &g_sndBgm, 1 );

}// end of Intro_Main_Init()


//@@
//-----------------------------------------------------------------------------
int Ending_Loop()
{
	static int nFrameNum   = 0;
	static int nEndingCount = 0;

//	if( GI_KeyDownEx( &Input, GIK_START ) )
//		return 3;


	// xÈ¸ ¹Ýº¹
	if( nEndingCount >= ENDING_ANI_REPEAT )
	{
		nFrameNum   = 0;
		nEndingCount = 0;
		GPCM_StopAll();
		return 2;
	}
	

	GDS_DIBDraw8( &picEndList[nFrameNum],  0,0,  
				  Display.m_pGDSBack,  0,0,  
				  0,0 );


	TIMER_BEGIN( g_timer )

		nFrameNum++;
		if( nFrameNum == ENDING_PIC_LIST )
		{
			nEndingCount++;
			nFrameNum %= ENDING_PIC_LIST;
		}

	TIMER_END( g_timer )


	// Flip
	GOSD_Show( &Osd, Display.m_pGDSBack );
	GD_Flip( &Display );

	return 1;
}// end of Ending_Loop()

