
#include "GameStage.h"



//@@ Global Vars
//-----------------------------------------------------------------------------
extern stGPDISPLAY		Display;
extern stGPINPUT		Input;
extern stGPOSD			Osd;



//##@@
//-----------------------------------------------------------------------------
void STAGE_Load( stSTAGE* pST, 
				 stGAMEPIC_LOADLIST* pPicList,
				 stGAMESND_LOADLIST* pSndList )
{
	
	// pic
	GAMEPIC_Load( &pST->dataPic, pPicList );

	// sound
	GAMESND_Load( &pST->dataSnd, pSndList );

}// end of STAGE_Load()


//@@
//-----------------------------------------------------------------------------
void STAGE_Unload( stSTAGE* pST )
{
	//
	GPCM_StopAll();

	//
	STAGE_BullList_Delete( pST );

	// pic
	GAMEPIC_Delete( &pST->dataPic );

	// sound
	GAMESND_Delete( &pST->dataSnd );

}// end of St3_Unload()




//@@
//-----------------------------------------------------------------------------
void STAGE_Init( stSTAGE* pST, stSTAGESET* pSet )
{

//// 새로운 화면에 팔레트 적용
	GDP_Delete( &Display.m_hGP );

	GDP_GetPalEntryDIB8( &pST->dataPic.map1, Display.m_gpe );
	GDP_Init( &Display, Display.m_gpe );

	
////
	STAGE_BullList_Delete( pST );


//// bull
	STAGE_BullList_Init	( pST, 
							pSet->bull_count, 
							pSet->bull_maxSpeedX,  pSet->bull_maxSpeedY,
							pSet->bull_speedSignX, pSet->bull_speedSignY, 
							pSet->bull_colorIdx,   pSet->bull_bTrans );
	pST->bull_mode = pSet->bull_mode;


//// player
	STAGE_Player_Init	( pST, 
							pSet->pl_initX,    pSet->pl_initY, 
							pSet->pl_speedX,   pSet->pl_speedY, 
							pSet->pl_colorIdx, pSet->pl_bTrans );
//// map1
	STAGE_Map1_Init		( pST, 
							pSet->map1_initX,  pSet->map1_initY, 
							pSet->map1_speedX, pSet->map1_speedY );
//// map2
	STAGE_Map2_Init		( pST, 
							pSet->map2_initX,    pSet->map2_initY, 
							pSet->map2_speedX,   pSet->map2_speedY,
							pSet->map2_colorIdx, pSet->map2_bTrans );

//// num
	GAMENUM_Init( &pST->numTime,  
		pSet->num_limitSec,  
		pSet->num_coordX, pSet->num_coordY,  
		DIB_GetHeight(&pST->dataPic.timeNum),
		DIB_GetWidth(&pST->dataPic.timeNum)/10,  
		pSet->num_colorIdx, pSet->num_bTrans ); 

	GAMENUM_TimeStart( &pST->numTime ); 

////

	GPCM_Play( &pST->dataSnd.bgm, TRUE );

	
}// end of STAGE_Init()


//@@
//-----------------------------------------------------------------------------
int STAGE_Loop( stSTAGE* pST )
{
	
	static int i = 0;

	static stDIB* pPicPlTemp = NULL;


//// map1
	GAMEMAP_Show( &pST->map1, &pST->dataPic.map1, Display.m_pGDSBack );
	GAMEMAP_Scroll( &pST->map1 );


//// map2
	if( !DIB_IsEmpty( &pST->dataPic.map2 ) )
	{
		GAMEMAP_Show( &pST->map2, &pST->dataPic.map2, Display.m_pGDSBack );
		GAMEMAP_Scroll( &pST->map2 );
	}


//// bullet
	for( i=0; i<pST->nObjBullCount; i++ )
	{
		//GAMEOBJ_MoveLoop( &pST->pObjBullList[i] );
		GAMEOBJ_Move( &pST->pObjBullList[i], 
					 pST->bull_mode, 
					 pST->objPlayer.x,
					 pST->objPlayer.y );


		GAMEOBJ_Show( &pST->pObjBullList[i], 
					  &pST->dataPic.bullet, 
					  Display.m_pGDSBack );
	}
	
//// player

	// input
	if( GI_KeyDownEx( &Input, GIK_UP    ) ) {
		GAMEOBJ_MoveTo( &pST->objPlayer, 0, -pST->objPlayer.vy );
	}
	else
		if( GI_KeyDownEx( &Input, GIK_DOWN  ) ) {
		GAMEOBJ_MoveTo( &pST->objPlayer, 0,  pST->objPlayer.vy );
	}

	if( GI_KeyDownEx( &Input, GIK_LEFT  ) ) {
		GAMEOBJ_MoveTo( &pST->objPlayer, -pST->objPlayer.vx, 0 );
		pPicPlTemp = &pST->dataPic.playerL;
	}
	else
	if( GI_KeyDownEx( &Input, GIK_RIGHT ) ) {
		GAMEOBJ_MoveTo( &pST->objPlayer,  pST->objPlayer.vx, 0 );
		pPicPlTemp = &pST->dataPic.playerR;
	}
	else
		pPicPlTemp = &pST->dataPic.player;

	// out range
	GAMEOBJ_CollideScreen( &pST->objPlayer );

	// show
	GAMEOBJ_Show( &pST->objPlayer, pPicPlTemp, Display.m_pGDSBack );


//// 시간
	if( GAMENUM_IsTimeOut( &pST->numTime ) ) 
	{
		return 3;
	}
	GAMENUM_Show( &pST->numTime, 
				  &pST->dataPic.timeNum, &pST->dataPic.timeNumBG, 
				  Display.m_pGDSBack );


//// 충돌검사
	for( i=0; i<pST->nObjBullCount; i++ )
	{
		if( GAMEOBJ_CollideRect( &pST->objPlayer, &pST->pObjBullList[i] ) )
		{

//			GpTextOut( NULL, Display.m_pGDSBack, 
//				       2, 240-20, 
//					   "충돌", OSD_TEXT_COLOR2 );
			GPCM_Play( &pST->dataSnd.efx, FALSE );

			if( !GI_KeyDownEx( &Input, GIK_R ) )
				return 2;
		}
	}
	

	// Flip
	GOSD_Show( &Osd, Display.m_pGDSBack );
	GD_Flip( &Display );

	return 1;
}// end of St3_Loop()



//@@
//-----------------------------------------------------------------------------
void STAGE_BullList_Init( stSTAGE* pST,
						  int nBullCount,
						  int maxSpeedX, int maxSpeedY,
						  int bSignX, int bSignY,
						  int colorIdx, int bTrans )
{
	int i=0;
	int speedX, speedY;


	// 총알 만들기
	pST->nObjBullCount = nBullCount;
	
	pST->pObjBullList = (stGAMEOBJ*) gp_mem_func.malloc( sizeof(stGAMEOBJ) 
													* pST->nObjBullCount );

	gp_str_func.memset( pST->pObjBullList, 0, sizeof(stGAMEOBJ) 
											  * pST->nObjBullCount );

	// 적절한 값으로 초기화
	for( i=0; i<pST->nObjBullCount; i++ )
	{
		
		//속도의 +- 여부
		if( bSignX )
			speedX = (rand()%maxSpeedX+1) * ( rand()%2 ? -1:1 );
		else
			speedX = (rand()%maxSpeedX+1);

		if( bSignY )
			speedY = (rand()%maxSpeedY+1) * ( rand()%2 ? -1:1 );
		else
			speedY = (rand()%maxSpeedY+1);


		if( maxSpeedX == 0 ) speedX = 0;
		if( maxSpeedY == 0 ) speedY = 0;


		GAMEOBJ_Init( &pST->pObjBullList[i],

					rand()%LCD_W, 
					rand()%(LCD_H-40),

					DIB_GetWidth( &pST->dataPic.bullet ), 
					DIB_GetHeight( &pST->dataPic.bullet ),

					speedX, speedY,

					0,
					1,
					
					0,1 );
	}
	
}// end of STAGE_BullList_Init()


//@@
//-----------------------------------------------------------------------------
void STAGE_BullList_Delete( stSTAGE* pST )
{
	if( pST->pObjBullList != NULL )
	{
		gp_mem_func.free( pST->pObjBullList );
		pST->pObjBullList = NULL;
		pST->nObjBullCount = 0;
	}
}// end of STAGE_BullList_Delete()


//@@
//-----------------------------------------------------------------------------
void STAGE_Player_Init( stSTAGE* pST, 
					   int initX, int initY,
					   int speedX, int speedY,
					   int colorIdx, int bTrans )
{
	GAMEOBJ_Init( &pST->objPlayer, 

				initX, initY,

				DIB_GetWidth( &pST->dataPic.player ), 
				DIB_GetHeight( &pST->dataPic.player ), 

				speedX, speedY,

				0,
				1,

				colorIdx, bTrans );

}// end of STAGE_Player_Init()


//@@
//-----------------------------------------------------------------------------
void STAGE_Map1_Init( stSTAGE* pST,
					  int initX, int initY,
					  int speedX, int speedY  )
{

	GAMEMAP_Init( &pST->map1, 
				initX, initY,
				DIB_GetHeight( &pST->dataPic.map1 ),
				DIB_GetWidth( &pST->dataPic.map1 ),
				speedX, speedY,
				0,
				0,0 );

}// end of STAGE_Map1_Init()


//@@
//-----------------------------------------------------------------------------
void STAGE_Map2_Init( stSTAGE* pST,
					  int initX, int initY,
					  int speedX, int speedY,  
					  int colorIdx, int bTrans )
{
	if( DIB_IsEmpty( &pST->dataPic.map2 ) ) return;

	GAMEMAP_Init( &pST->map2, 
				initX, initY,
				DIB_GetHeight( &pST->dataPic.map2 ),
				DIB_GetWidth( &pST->dataPic.map2 ),
				speedX, speedY,
				0,
				colorIdx, bTrans );

}// end of STAGE_Map2_Init()



