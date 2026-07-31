
//@@ Include - Core
//-----------------------------------------------------------------------------
#include "gpstdlib.h"
#include "gpstdio.h"

#include "gpDisplay.h"
#include "gpInput.h"
#include "gpPCM.h"
#include "gpOSD.h"




#include "GameObj.h"



//##
//@@---------------------------------------------------------------------------
void GAMEOBJ_InitMember( stGAMEOBJ* pObj )
{
	gp_str_func.memset( pObj, 0, sizeof(stGAMEOBJ) );

}// end of GAMEOBJ_InitMember()


//@@---------------------------------------------------------------------------
void GAMEOBJ_Init	( stGAMEOBJ* pObj,
					int iniX, int iniY,		    
					int flyW, int flyH,
					int xV, int yV,
					int iniDir,
					int iniLife,
					int colorIdx, int bTransColor )
{
	pObj->x		= iniX;
	pObj->y		= iniY;
	pObj->w		= flyW;
	pObj->h		= flyH;

	pObj->vx	= xV;
	pObj->vy	= yV;

	pObj->dir	= iniDir;

	pObj->life	= iniLife;

	pObj->clrIdx = colorIdx;
	pObj->bTrans = bTransColor;

	GST_Start( &pObj->tMoveLimit,  OBJ_MOVE_LIMIT  );
	GST_Start( &pObj->tMoveAction, OBJ_MOVE_ACTION );

}// end of GAMEOBJ_Init()


//@@---------------------------------------------------------------------------
void GAMEOBJ_Show  ( stGAMEOBJ* pObj,
				    stDIB* pFlySrcPic, 
					GPDRAWSURFACE* pGDSDest )
{

	GDS_DIBDraw8( pFlySrcPic, 
		          0, 0,  
				  pGDSDest,  
				  pObj->x, pObj->y,
				  pObj->clrIdx, pObj->bTrans );

}// end of GAMEOBJ_Show()


/*
#define MOVE_NORMAL		  0
#define MOVE_LOOP		  1
#define MOVE_BOUND		  2
#define MOVE_TRACKING	  3
#define MOVE_ESCAPE		  4
#define MOVE_CHANGEDIR    5
*/

//@@---------------------------------------------------------------------------
void GAMEOBJ_Move  ( stGAMEOBJ* pObj, 
					 int mode, 
					 int targetX, int targetY )
{

	TIMER_BEGIN( pObj->tMoveLimit )


	switch( mode )
	{

		case MOVE_NORMAL:

			pObj->x		+= pObj->vx;
			pObj->y		+= pObj->vy;

			break; // MOVE_NORMAL


		case MOVE_LOOP:

			pObj->x		+= pObj->vx;
			pObj->y		+= pObj->vy;

			if( pObj->x < 0 )
				pObj->x = LCD_W - pObj->w;

			if( pObj->x > LCD_W )
				pObj->x = 0;

			if( pObj->y < 0 )
				pObj->y = LCD_H - pObj->h;

			if( pObj->y > LCD_H )
				pObj->y = 0;

			break; // MOVE_LOOP


		case MOVE_BOUND:

			pObj->x		+= pObj->vx;
			pObj->y		+= pObj->vy;

			if( pObj->x <= 0 )
				pObj->vx = -pObj->vx;
			if( pObj->x >= LCD_W-pObj->w )
				pObj->vx = -pObj->vx;

			if( pObj->y <= 0 )
				pObj->vy = -pObj->vy;
			if( pObj->y >= LCD_H-pObj->h )
				pObj->vy = -pObj->vy;

			break; // MOVE_LOOP


		case MOVE_TRACKING:

			TIMER_BEGIN( pObj->tMoveAction )

			if( (rand()%3) )
			{
				// to east
				if( pObj->x < targetX )
					pObj->vx = abs(pObj->vx);
				// to west
				if( pObj->x > targetX )
					pObj->vx = -abs(pObj->vx);

				// to north
				if( pObj->y < targetY )
					pObj->vy = abs(pObj->vy);
				// to south
				if( pObj->y > targetY )
					pObj->vy = -abs(pObj->vy);
			}

			TIMER_END( pObj->tMoveAction )

			pObj->x		+= pObj->vx;
			pObj->y		+= pObj->vy;

			if( pObj->x <= 0 )
				pObj->vx = -pObj->vx;
			if( pObj->x >= LCD_W-pObj->w )
				pObj->vx = -pObj->vx;

			if( pObj->y <= 0 )
				pObj->vy = -pObj->vy;
			if( pObj->y >= LCD_H-pObj->h )
				pObj->vy = -pObj->vy;

			break; // MOVE_TRACKING


		case MOVE_CHANGEDIR:

			pObj->x		+= pObj->vx;
			pObj->y		+= pObj->vy;

			TIMER_BEGIN( pObj->tMoveAction )

				pObj->vx = ( (rand()%2) ? -1:1 ) * pObj->vx;
				pObj->vy = ( (rand()%2) ? -1:1 ) * pObj->vy;

			TIMER_END( pObj->tMoveAction )

			if( pObj->x <= 0 )
				pObj->vx = -pObj->vx;
			if( pObj->x >= LCD_W-pObj->w )
				pObj->vx = -pObj->vx;

			if( pObj->y <= 0 )
				pObj->vy = -pObj->vy;
			if( pObj->y >= LCD_H-pObj->h )
				pObj->vy = -pObj->vy;

			break; // MOVE_CHANGEDIR

	}//switch


	TIMER_END( pObj->tMoveLimit )

}// end of GAMEOBJ_Move()


//@@---------------------------------------------------------------------------
void GAMEOBJ_MoveLoop  ( stGAMEOBJ* pObj )
{
	pObj->x		+= pObj->vx;
	pObj->y		+= pObj->vy;

	if( pObj->x < 0 )
		pObj->x = LCD_W - pObj->w;

	if( pObj->x > LCD_W )
		pObj->x = 0;

	if( pObj->y < 0 )
		pObj->y = LCD_H - pObj->h;

	if( pObj->y > LCD_H )
		pObj->y = 0;

}// end of GAMEOBJ_Move()


//@@---------------------------------------------------------------------------
void GAMEOBJ_MoveTo( stGAMEOBJ* pObj, int relativeX, int relativeY )
{
	
	pObj->x		+= relativeX;
	pObj->y		+= relativeY;

}// end of GAMEOBJ_MoveTo()


//@@---------------------------------------------------------------------------
void GAMEOBJ_MoveToXY  ( stGAMEOBJ* pObj, int absoluteX, int absoluteY )
{
	pObj->x		= absoluteX;
	pObj->y		= absoluteY;

}// end of GAMEOBJ_MoveToXY()


//@@---------------------------------------------------------------------------
void GAMEOBJ_ChangeSpeed  ( stGAMEOBJ* pObj, int newVX, int newVY )
{
	pObj->vx	= newVX;
	pObj->vy	= newVY;

}// end of GAMEOBJ_ChnageSpeed()


//@@---------------------------------------------------------------------------
void GAMEOBJ_CollideScreen( stGAMEOBJ* pObj )
{

	if( pObj->x < 0                ) pObj->x = 0;
	if( pObj->x > LCD_W -(pObj->w) ) pObj->x = LCD_W -(pObj->w);
	if( pObj->y < 0                ) pObj->y = 0;
	if( pObj->y > LCD_H -(pObj->h) ) pObj->y = LCD_H -(pObj->h);

}// end of GAMEOBJ_CollideScreen()


//@@---------------------------------------------------------------------------
int GAMEOBJ_CollideRect( stGAMEOBJ* pObjS, stGAMEOBJ* pObjT )
{

	int sGapL = pObjS->w * 1 / 4;
	int sGapT = pObjS->h * 1 / 4;
	int sGapR = pObjS->w * 1 / 4;
	int sGapB = pObjS->h * 1 / 4;

	int tGapL = pObjT->w * 1 / 4;
	int tGapT = pObjT->h * 1 / 4;
	int tGapR = pObjT->w * 1 / 4;
	int tGapB = pObjT->h * 1 / 4;

	int sLeft	= pObjS->x +sGapL;
	int sTop	= pObjS->y +sGapT;
	int sRight	= pObjS->x + pObjS->w -sGapR;
	int sBottom	= pObjS->y + pObjS->h -sGapB;

	int tLeft	= pObjT->x +tGapL;
	int tTop	= pObjT->y +tGapT;
	int tRight	= pObjT->x + pObjT->w -tGapR;
	int tBottom	= pObjT->y + pObjT->h -tGapB;


	//////// 충돌이 아닌 경우
	//(1)
	if( sRight  < tLeft   ) return FALSE;
	//(2)
	if( sLeft   > tRight  ) return FALSE;
	//(3)
	if( sBottom < tTop    ) return FALSE;
	//(4)
	if( sTop    > tBottom ) return FALSE;


	//////// 충돌이 아닌 경우를 제외한 나머지
	return TRUE;

}// GAMEOBJ_CollideRect()





//##
//@@---------------------------------------------------------------------------
void GAMEMAP_InitMember( stGAMEMAP* pMap )
{
	gp_str_func.memset( pMap, 0, sizeof(stGAMEMAP) );

}// end of GAMEMAP_InitMember()


//@@---------------------------------------------------------------------------
void GAMEMAP_Init  ( stGAMEMAP* pMap,
				    int iniX, int iniY,
					int mapW, int mapH,
					int xV, int yV,
					int iniDir,
					int colorIdx, int bTransColor )
{
	pMap->x		= iniX;
	pMap->y		= iniY;
	pMap->w		= mapW;
	pMap->h		= mapH;

	pMap->vx	= xV;
	pMap->vy	= yV;

	pMap->dir	= iniDir;

	pMap->clrIdx = colorIdx;
	pMap->bTrans = bTransColor;

}// end of GAMEMAP_Init()


//@@---------------------------------------------------------------------------
void GAMEMAP_Scroll  ( stGAMEMAP* pMap )
{
	if( pMap->vy )
	{
		pMap->y += pMap->vy;
		pMap->y %= (pMap->h - LCD_H);
	}

}// end of GAMEMAP_Scroll()


//@@---------------------------------------------------------------------------
void GAMEMAP_Show  ( stGAMEMAP* pMap,
				    stDIB* pMapSrcPic, 
					GPDRAWSURFACE* pGDSDest )
{

//	GDS_DIBDraw8( pMapSrcPic, 
//		          0, (pMap->h -LCD_H) -pMap->y,  
//				  pGDSDest,  
//				  0,0,  
//				  clrIdx, bTrans );

	if( pMap->vy == 0 )
	{
		GDS_DIBDraw8WH( pMapSrcPic, 
						0, 0,  
						LCD_W, LCD_H,
						pGDSDest,  
						0,0,  
						pMap->clrIdx, pMap->bTrans );
	}
	else
		GDS_DIBDraw8WH( pMapSrcPic, 
						0, (pMap->h -LCD_H) -pMap->y,  
						LCD_W, LCD_H,
						pGDSDest,  
						0,0,  
						pMap->clrIdx, pMap->bTrans );

}// end of GAMEMAP_Show()



//##
//@@---------------------------------------------------------------------------
void GAMENUM_InitMember( stGAMENUM* pNum )
{
	gp_str_func.memset( pNum, 0, sizeof(stGAMENUM) );

}// end of GAMENUM_InitMember()


//@@---------------------------------------------------------------------------
void GAMENUM_Init( stGAMENUM* pNum,
				   int limitSec,
				   int coordX, int coordY,
				   int numTileW, int numTileH,
				   int colorIdx, int bTransColor )
{

	pNum->sec1 = 0;
	pNum->secM100 = 0;

	pNum->nLimitSec = limitSec;


	pNum->scrX	= coordX;
	pNum->scrY	= coordY;
	pNum->tileW = numTileW; 
	pNum->tileH = numTileH;

	pNum->clrIdx = colorIdx;
	pNum->bTrans = bTransColor;

}// end of GAMENUM_Init()




//@@---------------------------------------------------------------------------
void GAMENUM_Show( stGAMENUM* pNum,
				   stDIB* pNumSrcPic,
				   stDIB* pNumBGSrcPic,
				   GPDRAWSURFACE* pGDSDest )
{
	static int scrFixX = 3;
	static int scrFixY = 0;

	int reverse = pNum->nLimitSec - pNum->sec1;

	int sec10 = reverse / 10;
	int sec1  = reverse % 10;
	int sec01 = pNum->secM100;

	int picY = 0;

	if( DIB_IsEmpty( pNumSrcPic ) ) return;

	// BG
	if( !DIB_IsEmpty( pNumBGSrcPic ) ) 
	{
		GDS_DIBDraw8( pNumBGSrcPic, 
					  0, 0, 
					  pGDSDest,  
					  pNum->scrX, 
					  pNum->scrY,  
					  pNum->clrIdx, pNum->bTrans );
	}



	// 10초
	picY = pNum->tileH * sec10;

	GDS_DIBDraw8WH( pNumSrcPic, 
		          0, picY, 
				  pNum->tileW, pNum->tileH,  
				  pGDSDest,  
				  pNum->scrX +scrFixX, 
				  pNum->scrY +scrFixY,  
				  pNum->clrIdx, pNum->bTrans );

	// 1초
	picY = pNum->tileH * sec1;

	GDS_DIBDraw8WH( pNumSrcPic, 
		          0, picY,  
				  pNum->tileW, pNum->tileH,  
				  pGDSDest,  
				  pNum->scrX +scrFixX +pNum->tileW, 
				  pNum->scrY +scrFixY,  
				  pNum->clrIdx, pNum->bTrans );

	// 0.1초
	picY = pNum->tileH * sec01;

	GDS_DIBDraw8WH( pNumSrcPic, 
		          0, picY,  
				  pNum->tileW, pNum->tileH,  
				  pGDSDest,  
				  pNum->scrX +scrFixX +pNum->tileW +pNum->tileW + 4, 
				  pNum->scrY +scrFixY,  
				  pNum->clrIdx, pNum->bTrans );

}// end of GAMENUM_Show()


//@@---------------------------------------------------------------------------
void GAMENUM_TimeStart ( stGAMENUM* pNum )
{
	GST_Start( &pNum->timerM100, 100 );
}// end of GAMENUM_TimeStart()


//@@---------------------------------------------------------------------------
int  GAMENUM_IsTimeOut ( stGAMENUM* pNum )
{
	TIMER_BEGIN( pNum->timerM100 )
	
		pNum->secM100++;

		if( pNum->secM100 >= 10 )
		{
			pNum->secM100 = 0;
			pNum->sec1++;
		}

		if( pNum->sec1 >= pNum->nLimitSec )
		{
			pNum->sec1 = 0;
			pNum->secM100 = 0;

			return TRUE;
		}

	TIMER_END( pNum->timerM100 )

	return FALSE;
}// GAMENUM_TimePass()
