/******************************************************************************
*
*
*
******************************************************************************/


//@@Include
//-----------------------------------------------------------------------------
#include "gpMain.h"

#include "gpSysTimer.h"
#include "gpDib.h"

#include "gpDisplay.h"
#include "gpInput.h"
#include "gpPCM.h"

#include "gpOSD.h"

#include "GameDefines.h"
#include "GameStage.h"
#include "GameIntro.h"
#include "GameEnding.h"
#include "GameEndr.h"



//@@Global
//-----------------------------------------------------------------------------

char*			AppPath = NULL;

stGPDISPLAY		Display;
stGPINPUT		Input;
stGPOSD			Osd;

int				game_state =
							INTRO_LOAD; 
							//ST1_LOAD;
							//ST2_LOAD;
							//ST3_LOAD;
							//ST4_LOAD;
							//ST5_LOAD;
							//END_LOAD;
							//ENDR_LOAD;


stDIB			g_picLoading;						
stDIB			g_picGameOver[2];						


stGPPCM			g_sndBgm;
stGPPCM			g_sndEfx;
stGPSYSTIMER	g_timer;



//@@
//-----------------------------------------------------------------------------

//st1
stSTAGE				st1;

stGAMEPIC_LOADLIST	st1PicList = {  "st1back2.bmp",
									NULL,
									"st1p.bmp",	
									"st1p.bmp",
									"st1p.bmp",	
									NULL,
									"st1bull.bmp",
									"st1num.bmp",	
									NULL,
									NULL };

stGAMESND_LOADLIST	st1SndList = {  NULL,
									NULL  };

stSTAGESET st1set = {
							30,			//	bull_count;
							MOVE_BOUND,
							2,2,		//	bull_maxSpeedX;	 bull_maxSpeedY;
							TRUE,FALSE, //	bull_speedSignX; bull_speedSignY;
							0, TRUE,	//	bull_colorIdx;	 bull_bTrans;

							148, 196,	//	pl_initX;		 pl_initY;
							2,2,		//	pl_speedX;		 pl_speedY;
							0, TRUE,	//	pl_colorIdx;	 pl_bTrans;

							0,0,		//	map1_initX;		 map1_initY;
							0,0,		//	map1_speedX;	 map1_speedY;

							0,0,		//	map2_initX;		 map2_initY;
							0,0,		//	map2_speedX;	 map2_speedY;
							0, 0,		//	map2_colorIdx;	 map2_bTrans;

							30,			//	num_limitSec;
							10,10,		//	num_coordX;		 num_coordY;
							215,TRUE	//	num_colorIdx;	 num_bTrans;
};

	
//st2
stSTAGE				st2;

stGAMEPIC_LOADLIST	st2PicList = {  "st2back.bmp",	
									NULL,
									"st2p.bmp",	
									"st2p.bmp",
									"st2p.bmp",	
									NULL,
									"st2bull.bmp",
									"st2num.bmp",	
									NULL,
									NULL };

stGAMESND_LOADLIST	st2SndList = {  "st2bgm.sef",
									NULL  };

stSTAGESET st2set = {
							35,			//	bull_count;
							MOVE_LOOP,
							2,2,		//	bull_maxSpeedX;	 bull_maxSpeedY;
							TRUE,FALSE,	//	bull_speedSignX; bull_speedSignY;
							0, TRUE,	//	bull_colorIdx;	 bull_bTrans;

							148, 196,	//	pl_initX;		 pl_initY;
							2,2,		//	pl_speedX;		 pl_speedY;
							0, TRUE,	//	pl_colorIdx;	 pl_bTrans;

							0,0,		//	map1_initX;		 map1_initY;
							0,1,		//	map1_speedX;	 map1_speedY;

							0,0,		//	map2_initX;		 map2_initY;
							0,0,		//	map2_speedX;	 map2_speedY;
							0, FALSE,	//	map2_colorIdx;	 map2_bTrans;

							30,			//	num_limitSec;
							10,10,		//	num_coordX;		 num_coordY;
							0,TRUE		//	num_colorIdx;	 num_bTrans;
};


//st3
stSTAGE				st3;

stGAMEPIC_LOADLIST	st3PicList = {  "st3back.bmp",	
									"st3back2.bmp",
									"st3p2.bmp",	
									"st3p1.bmp",
									"st3p3.bmp",	
									"st3pout.bmp",
									"st3bull.bmp",
									"st3num.bmp",	
									"st3numbg.bmp",
									NULL };

stGAMESND_LOADLIST	st3SndList = {  "st3bgm.sef",
									"st3pout.sef"  };

stSTAGESET st3set = {
							43,			//	bull_count;
							MOVE_CHANGEDIR,
							2,2,		//	bull_maxSpeedX;	 bull_maxSpeedY;
							TRUE,FALSE,	//	bull_speedSignX; bull_speedSignY;
							0, TRUE,	//	bull_colorIdx;	 bull_bTrans;

							148, 196,	//	pl_initX;		 pl_initY;
							3,3,		//	pl_speedX;		 pl_speedY;
							0, TRUE,	//	pl_colorIdx;	 pl_bTrans;

							0,0,		//	map1_initX;		 map1_initY;
							0,1,		//	map1_speedX;	 map1_speedY;

							0,0,		//	map2_initX;		 map2_initY;
							0,4,		//	map2_speedX;	 map2_speedY;
							185, TRUE,	//	map2_colorIdx;	 map2_bTrans;

							30,			//	num_limitSec;
							10,10,		//	num_coordX;		 num_coordY;
							215,TRUE	//	num_colorIdx;	 num_bTrans;
};


//st4
stSTAGE				st4;

stGAMEPIC_LOADLIST	st4PicList = {  "st4back.bmp",	
									"st4back2.bmp",
									"st4pc1.bmp",	
									"st4pl1.bmp",
									"st4pr1.bmp",	
									"st4pout.bmp",
									"st4bull.bmp",
									"st4num.bmp",	
									"st4numbg.bmp",
									NULL };

stGAMESND_LOADLIST	st4SndList = {  "st4bgm.sef",
									"st4pout.sef"  };

stSTAGESET st4set = {
							35,			//	bull_count;
							MOVE_CHANGEDIR,
							3,3,		//	bull_maxSpeedX;	 bull_maxSpeedY;
							TRUE,TRUE,	//	bull_speedSignX; bull_speedSignY;
							0, TRUE,	//	bull_colorIdx;	 bull_bTrans;

							148, 196,	//	pl_initX;		 pl_initY;
							3,3,		//	pl_speedX;		 pl_speedY;
							117, TRUE,	//	pl_colorIdx;	 pl_bTrans;

							0,0,		//	map1_initX;		 map1_initY;
							0,1,		//	map1_speedX;	 map1_speedY;

							0,0,		//	map2_initX;		 map2_initY;
							0,4,		//	map2_speedX;	 map2_speedY;
							132, TRUE,	//	map2_colorIdx;	 map2_bTrans;

							30,			//	num_limitSec;
							10,10,		//	num_coordX;		 num_coordY;
							1,TRUE		//	num_colorIdx;	 num_bTrans;
};

//st5
stSTAGE				st5;

stGAMEPIC_LOADLIST	st5PicList = {  "st5back.bmp",	
									NULL,
									"st5p2.bmp",	
									"st5p1.bmp",
									"st5p3.bmp",	
									NULL,
									"st5bull.bmp",
									NULL,	
									NULL,
									"st5alert.bmp" };

stGAMESND_LOADLIST	st5SndList = {  "st5bgm.sef",
									"st5pout.sef"  };

stSTAGESET st5set = {
							40,			//	bull_count;
							MOVE_LOOP,
							1,4,		//	bull_maxSpeedX;	 bull_maxSpeedY;
							TRUE,FALSE,	//	bull_speedSignX; bull_speedSignY;
							0, TRUE,	//	bull_colorIdx;	 bull_bTrans;

							148, 216,	//	pl_initX;		 pl_initY;
							4,0,		//	pl_speedX;		 pl_speedY;
							0, TRUE,	//	pl_colorIdx;	 pl_bTrans;

							0,0,		//	map1_initX;		 map1_initY;
							0,1,		//	map1_speedX;	 map1_speedY;

							0,0,		//	map2_initX;		 map2_initY;
							0,4,		//	map2_speedX;	 map2_speedY;
							185, TRUE,	//	map2_colorIdx;	 map2_bTrans;

							10,			//	num_limitSec;
							10,10,		//	num_coordX;		 num_coordY;
							215,TRUE	//	num_colorIdx;	 num_bTrans;
};



//@@GpMain
//-----------------------------------------------------------------------------
void GpMain(void * arg)
{		
	System_Init();
	
    while( 1 )
    {//while
		
//		if(    GI_KeyDownEx( &Input, GIK_L )
//		    && GI_KeyDownEx( &Input, GIK_R )
//		    && GI_KeyDownEx( &Input, GIK_START )
//		    && GI_KeyDownEx( &Input, GIK_SELECT ) )
//			break;

		System_Main();

	}//while

	System_Shutdown();

}// end of GpMain()



//@@
//-----------------------------------------------------------------------------
void System_Init()
{
	
#if GP_DBG	
	GpAppPathSet("gp:\\game\0", 20);	// 두번째 인자는 대충 큰값을 써줍시다.
										// 어치라 null 문자를 넘겨주니깐
#endif

	AppPath = GpAppPathGet( NULL );		// 현재 실행파일의 경로를 얻어옵시다.
										// 인자는 null 또는 int * 형 변수. 
										// null이 아니면 app_path의 길이를 알려줍니다.

//// Core

	// Display
	GD_InitMember( &Display );
	GD_Init( &Display, 8, NULL );

	GpTextOut( NULL, Display.m_pGDSPri, 5, 10, 
				"Graphic System Initialized", 
				0 );		

	// Input
	GI_InitMember( &Input );
	GI_Init( &Input );

	GpTextOut( NULL, Display.m_pGDSPri, 5, 25, 
				"Input System Initialized", 
				0 );		

	// Sound
	GPCM_Init( PCM_M11, PCM_8BIT );

	GpTextOut( NULL, Display.m_pGDSPri, 5, 40, 
				"Sound System Initialized", 
				0 );		



//// SMC 제어 초기화
	GpFatInit();
	// 기준Path 세팅 --> 이 경우는 상대경로
	GpRelativePathSet( "gp:\\gpmm\\escthis" );

	GpTextOut( NULL, Display.m_pGDSPri, 5, 55, 
				"SMC Initialized", 
				0 );		


//// Common

	srand( GpTickCountGet() );


	GpTextOut( NULL, Display.m_pGDSPri, 5, 70, 
				"Load Common Files...", 
				0 );		

	DIB_LoadFile( &g_picLoading,     "loading.bmp" );
	DIB_LoadFile( &g_picGameOver[0], "over1.bmp" );
	DIB_LoadFile( &g_picGameOver[1], "over2.bmp" );

	GpTextOut( NULL, Display.m_pGDSPri, 5, 70, 
				"Load Common Files... Done", 
				0 );		

//// OSD
	GOSD_Create( &Osd, &Input, FALSE );

//// misc.

	
}// end of System_Init()


//@@
//-----------------------------------------------------------------------------
void System_Shutdown()
{

//// OSD
	GOSD_Shutdown( &Osd );

//// Core

	// Sound
	GPCM_Shutdown();

	// Input
	GI_Shutdown( &Input );

	// Display
	GD_Shutdown( &Display );

}// end of System_Shutdown()


//@@
//-----------------------------------------------------------------------------
void System_Main()
{
	static int res = 0;

	GI_UpdateStateEx( &Input );


	switch( game_state )
	{//switch

		//// Intro
		case INTRO_LOAD:		
			NowLoading();
			Intro_Load();		
			game_state = INTRO_LOGO_INIT;		
			break;

		case INTRO_LOGO_INIT:	
			Intro_Logo_Init();	
			game_state = INTRO_LOGO_LOOP;		
			break;

		case INTRO_LOGO_LOOP:	
			if( !Intro_Logo_Loop() )
				game_state = INTRO_MAIN_INIT;
			break;

		case INTRO_MAIN_INIT:	
			Intro_Main_Init();	
			game_state = INTRO_MAIN_LOOP;		
			break;

		case INTRO_MAIN_LOOP:	
			res = Intro_Main_Loop();
			switch( res )
			{
				case STAGE_PLAY: game_state = INTRO_MAIN_LOOP;	break;
				case STAGE_OVER: game_state = INTRO_LOGO_INIT;	break;
				case STAGE_NEXT: game_state = INTRO_UNLOAD;		break;
			}
			break;

		case INTRO_UNLOAD:		
			Intro_Unload();		
			game_state = ST1_LOAD;			
			break;


		//// Stage 1
		case ST1_LOAD:	
			NowLoading();
			STAGE_Load( &st1, &st1PicList, &st1SndList );	
			game_state = ST1_INIT;				
			break;

		case ST1_INIT:			
			STAGE_Init( &st1, &st1set );			
			game_state = ST1_LOOP;				
			break;

		case ST1_LOOP:			
			res = STAGE_Loop( &st1 );
			switch( res )
			{
				case STAGE_PLAY: game_state = ST1_LOOP;			break;
				case STAGE_OVER: game_state = ST1_OVER_INIT;	break;
				case STAGE_NEXT: game_state = ST1_UNLOAD;		break;
			}
			break;

		case ST1_UNLOAD:		
			STAGE_Unload( &st1 );		
			game_state = ST2_LOAD;				
			break;

		case ST1_OVER_INIT:		
			GameOver_Init();
			game_state = ST1_OVER_LOOP;
			break;

		case ST1_OVER_LOOP:		
			if( !GameOver_Loop() )
				game_state = ST1_INIT;
			break;


		//// Stage 2
		case ST2_LOAD:	
			NowLoading();
			STAGE_Load( &st2, &st2PicList, &st2SndList );	
			game_state = ST2_INIT;				
			break;

		case ST2_INIT:			
			STAGE_Init( &st2, &st2set );			
			game_state = ST2_LOOP;				
			break;

		case ST2_LOOP:			
			res = STAGE_Loop( &st2 );
			switch( res )
			{
				case STAGE_PLAY: game_state = ST2_LOOP;			break;
				case STAGE_OVER: game_state = ST2_OVER_INIT;	break;
				case STAGE_NEXT: game_state = ST2_UNLOAD;		break;
			}
			break;

		case ST2_UNLOAD:		
			STAGE_Unload( &st2 );		
			game_state = ST3_LOAD;				
			break;

		case ST2_OVER_INIT:		
			GameOver_Init();
			game_state = ST2_OVER_LOOP;
			break;

		case ST2_OVER_LOOP:		
			if( !GameOver_Loop() )
				game_state = ST2_INIT;
			break;


		//// Stage 3
		case ST3_LOAD:	
			NowLoading();
			STAGE_Load( &st3, &st3PicList, &st3SndList );	
			game_state = ST3_INIT;				
			break;

		case ST3_INIT:			
			STAGE_Init( &st3, &st3set );			
			game_state = ST3_LOOP;				
			break;

		case ST3_LOOP:			
			res = STAGE_Loop( &st3 );
			switch( res )
			{
				case STAGE_PLAY: game_state = ST3_LOOP;			break;
				case STAGE_OVER: game_state = ST3_OVER_INIT;	break;
				case STAGE_NEXT: game_state = ST3_UNLOAD;		break;
			}
			break;

		case ST3_UNLOAD:		
			STAGE_Unload( &st3 );		
			game_state = ST4_LOAD;				
			break;

		case ST3_OVER_INIT:		
			GameOver_Init();
			game_state = ST3_OVER_LOOP;
			break;
			
		case ST3_OVER_LOOP:		
			if( !GameOver_Loop() )
				game_state = ST3_INIT;
			break;


		//// Stage 4
		case ST4_LOAD:	
			NowLoading();
			STAGE_Load( &st4, &st4PicList, &st4SndList );	
			game_state = ST4_INIT;				
			break;

		case ST4_INIT:			
			STAGE_Init( &st4, &st4set );			
			game_state = ST4_LOOP;				
			break;

		case ST4_LOOP:			
			res = STAGE_Loop( &st4 );
			switch( res )
			{
				case STAGE_PLAY: game_state = ST4_LOOP;			break;
				case STAGE_OVER: game_state = ST4_OVER_INIT;	break;
				case STAGE_NEXT: game_state = ST4_UNLOAD;		break;
			}
			break;

		case ST4_UNLOAD:		
			STAGE_Unload( &st4 );		
			game_state = ST5_LOAD;				
			break;

		case ST4_OVER_INIT:		
			GameOver_Init();
			game_state = ST4_OVER_LOOP;
			break;
			
		case ST4_OVER_LOOP:		
			if( !GameOver_Loop() )
				game_state = ST4_INIT;
			break;


		//// Stage 5
		case ST5_LOAD:	
			NowLoading();
			STAGE_Load( &st5, &st5PicList, &st5SndList );	
			game_state = ST5_INIT;				
			break;

		case ST5_INIT:			
			STAGE_Init( &st5, &st5set );			
			game_state = ST5_LOOP;				
			break;

		case ST5_LOOP:			
			res = STAGE_Loop( &st5 );
			switch( res )
			{
				case STAGE_PLAY: game_state = ST5_LOOP;			break;
				case STAGE_OVER: game_state = ST5_OVER_INIT;	break;
				case STAGE_NEXT: game_state = ST5_UNLOAD;		break;
			}
			break;

		case ST5_UNLOAD:		
			STAGE_Unload( &st5 );		
			game_state = END_LOAD;				
			break;

		case ST5_OVER_INIT:		
			GameOver_Init();
			game_state = ST5_OVER_LOOP;
			break;
			
		case ST5_OVER_LOOP:		
			if( !GameOver_Loop() )
				game_state = ST5_INIT;
			break;


		//// Ending
		case END_LOAD:		
			NowLoading();
			Ending_Load();		
			game_state = END_INIT;		
			break;

		case END_INIT:	
			Ending_Init();	
			game_state = END_LOOP;		
			break;

		case END_LOOP:	
			res = Ending_Loop();
			switch( res )
			{
				case STAGE_PLAY: game_state = END_LOOP;		break;
				case STAGE_OVER: game_state = END_UNLOAD;	break;
			}
			break;

		case END_UNLOAD:		
			Ending_Unload();		
			game_state = ENDR_LOAD;			
			break;


		//// End-roll
		case ENDR_LOAD:		
			NowLoading();
			Endr_Load();		
			game_state = ENDR_INIT;		
			break;

		case ENDR_INIT:	
			Endr_Init();	
			game_state = ENDR_LOOP;		
			break;

		case ENDR_LOOP:	
			res = Endr_Loop();
			switch( res )
			{
				case STAGE_PLAY: game_state = ENDR_LOOP;	break;
				case STAGE_OVER: game_state = ENDR_INIT;	break;
				case STAGE_NEXT: game_state = ENDR_UNLOAD;	break;
			}
			break;

		case ENDR_UNLOAD:		
			Endr_Unload();		
			game_state = INTRO_LOAD;			
			break;



	}//switch

	// Flip
	//GOSD_Show( &Osd, Display.m_pGDSBack );
	//GD_Flip( &Display );


}// end of System_Main()




//##
//@@---------------------------------------------------------------------------
void NowLoading()
{
	GDP_Delete( &Display.m_hGP );

	GDP_GetPalEntryDIB8( &g_picLoading, Display.m_gpe );
	GDP_Init( &Display, Display.m_gpe );

	GDS_DIBDraw8( &g_picLoading, 0,0, Display.m_pGDSPri, 0,0, 0,0 );

}// end of NowLoading()

//@@---------------------------------------------------------------------------
void GameOver_Init()
{
	GPCM_StopAll();
	
	GDP_Delete( &Display.m_hGP );

	GDP_GetPalEntryDIB8( &g_picGameOver[0], Display.m_gpe );
	GDP_Create( &Display.m_hGP, Display.m_gpe );
	

	GST_Start( &g_timer, 200 );

}// end of GameOver_Init()

//@@---------------------------------------------------------------------------
int GameOver_Loop()
{
	static int nFrameNum = 0;

	GDP_Attach( &Display.m_hGP );

	if( GI_KeyDownEx( &Input, GIK_START ) )
		return FALSE;

	GDS_DIBDraw8( &g_picGameOver[nFrameNum], 0,0, Display.m_pGDSBack, 0,0, 0,0 );

	TIMER_BEGIN( g_timer )

		nFrameNum++;
		nFrameNum %= 2;

	TIMER_END( g_timer )


	// Flip
	GOSD_Show( &Osd, Display.m_pGDSBack );
	GD_Flip( &Display );

	return TRUE;
}// end of GameOver_Loop()