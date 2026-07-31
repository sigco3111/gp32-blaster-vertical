#ifndef __GAME_STAGE_H__
#define __GAME_STAGE_H__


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
#include "GameBase.h"
#include "GameObj.h"



//@@Stage
//-----------------------------------------------------------------------------
typedef struct {

	int bull_count;
	int bull_mode;
	int bull_maxSpeedX;		int bull_maxSpeedY;
	int bull_speedSignX;	int bull_speedSignY;
	int bull_colorIdx;		int bull_bTrans;

	int pl_initX;			int pl_initY;
	int pl_speedX;			int pl_speedY;
	int pl_colorIdx;		int pl_bTrans;

	int map1_initX;			int map1_initY;
	int map1_speedX;		int map1_speedY;

	int map2_initX;			int map2_initY;
	int map2_speedX;		int map2_speedY;
	int map2_colorIdx;		int map2_bTrans;

	int num_limitSec;
	int num_coordX;			int num_coordY;
	int num_colorIdx;		int num_bTrans;

} stSTAGESET;


typedef struct {

	stGAMEPIC		dataPic;
	stGAMESND		dataSnd;

	stGAMEOBJ		objPlayer;
	stGAMEOBJ*		pObjBullList;
	int				nObjBullCount;
	int				bull_mode;
	
	stGAMEMAP		map1;
	stGAMEMAP		map2;

	stGAMENUM		numTime;

} stSTAGE;


void STAGE_Load				( stSTAGE* pST, 
								stGAMEPIC_LOADLIST* pPicList,
								stGAMESND_LOADLIST* pSndList );
void STAGE_Init				( stSTAGE* pST, stSTAGESET* pSet );
int  STAGE_Loop				( stSTAGE* pST );
void STAGE_Unload			( stSTAGE* pST );


void STAGE_BullList_Init	( stSTAGE* pST,
								int nBullCount,
								int maxSpeedX, int maxSpeedY,
								int bSignX, int bSignY,
								int colorIdx, int bTrans );

void STAGE_BullList_Delete	( stSTAGE* pST );

void STAGE_Player_Init		( stSTAGE* pST, 
								int initX, int initY,
								int speedX, int speedY,
								int colorIdx, int bTrans );

void STAGE_Map1_Init		( stSTAGE* pST,
								int initX, int initY,
								int speedX, int speedY  );

void STAGE_Map2_Init		( stSTAGE* pST,
								int initX, int initY,
								int speedX, int speedY,  
								int colorIdx, int bTrans );


#endif//__GAME_STAGE_H__
