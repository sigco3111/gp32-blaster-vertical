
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
#include "GameEndr.h"



//@@ Global Vars
//-----------------------------------------------------------------------------
extern stGPDISPLAY		Display;
extern stGPINPUT		Input;
extern stGPOSD			Osd;
extern int				game_state;


extern stGPPCM			g_sndBgm;
extern stGPPCM			g_sndEfx;
extern stGPSYSTIMER		g_timer;

stGPSYSTIMER		g_timerRoll;



//@@ Vars - Only this .c file
//-----------------------------------------------------------------------------
stDIB	picEndr;
stDIB	picEndrAniList[ ENDR_PIC_LIST ];



//##@@
//-----------------------------------------------------------------------------
void Endr_Load()
{
	int i=0;

	// staff roll
	DIB_Create( &picEndr );
	DIB_LoadFile( &picEndr, "stafroll.bmp" );

	// ani
	for( i=0; i<ENDR_PIC_LIST; i++ )
		DIB_Create( &picEndrAniList[i] );

	DIB_LoadFile( &picEndrAniList[ 0], "tv1.bmp" );
	DIB_LoadFile( &picEndrAniList[ 1], "tv2.bmp" );
	DIB_LoadFile( &picEndrAniList[ 2], "tv3.bmp" );
	DIB_LoadFile( &picEndrAniList[ 3], "tv4.bmp" );
	DIB_LoadFile( &picEndrAniList[ 4], "tv5.bmp" );


	// endroll bgm
	GPCM_LoadSef( &g_sndBgm, "endrbgm.sef" );

}// end of Endr_Load()


//@@
//-----------------------------------------------------------------------------
void Endr_Unload(void)
{
	int i=0;

	// pic
	DIB_Delete( &picEndr );

	// ani
	for( i=0; i<ENDR_PIC_LIST; i++ )
		DIB_Delete( &picEndrAniList[i] );

	// bgm
	GPCM_StopAll();

	GPCM_Stop( &g_sndBgm );
	GPCM_Delete( &g_sndBgm );

}// end of Endr_Unload()



//@@
//-----------------------------------------------------------------------------
void Endr_Init()
{
	GDP_Delete( &Display.m_hGP );

	GDP_GetPalEntryDIB8( &picEndr, Display.m_gpe );
	GDP_Init( &Display, Display.m_gpe );

	GST_Start( &g_timer, ENDR_ANI_TIME );

	GST_Start( &g_timerRoll, ENDR_SCROLL_TIME );

// all-done
	GPCM_Play( &g_sndBgm, 1 );

}// end of Endr_Init()


//@@
//-----------------------------------------------------------------------------
int Endr_Loop()
{
	static int nFrameNum	= 0;
	static int nScroll		= 0;
	static int nScrollV		= 1;

	if( GI_KeyDownEx( &Input, GIK_START ) )
		return 3;



	GDS_DIBDraw8( &picEndrAniList[nFrameNum],  0,0,  
				  Display.m_pGDSBack,  0,0,  
				  0,0 );

	GDS_DIBDraw8( &picEndr, 0, nScroll,
				  Display.m_pGDSBack,  
				  170, 0,  
				  0,1 );


	TIMER_BEGIN( g_timerRoll )

		nScroll += nScrollV;
		if( nScroll == (600-240) )
		{
			nFrameNum	= 0;
			nScroll		= 0;			
			nScrollV	= 1;
			return 2;
		}
	TIMER_END( g_timerRoll )

	TIMER_BEGIN( g_timer )

		nFrameNum++;
		nFrameNum %= ENDR_PIC_LIST;

	TIMER_END( g_timer )


	// Flip
	GOSD_Show( &Osd, Display.m_pGDSBack );
	GD_Flip( &Display );

	return 1;
}// end of Endr_Loop()

