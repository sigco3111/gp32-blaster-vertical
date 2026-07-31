
#ifndef __GAME_OBJ__
#define __GAME_OBJ__


#define OBJ_MOVE_ACTION  3000
#define OBJ_MOVE_LIMIT   40   //25fps

#define MOVE_NORMAL		  0
#define MOVE_LOOP		  1
#define MOVE_BOUND		  2
#define MOVE_TRACKING	  3
#define MOVE_CHANGEDIR    4


//@@GameObject
//-----------------------------------------------------------------------------
typedef struct {

	int		x, y;
	int		w, h;

	int		vx, vy;
	int		dir;

	int		life;

	uchar	clrIdx;
	int		bTrans;

	stGPSYSTIMER tMoveLimit;
	stGPSYSTIMER tMoveAction;

} stGAMEOBJ;



void GAMEOBJ_InitMember		( stGAMEOBJ* pObj );

void GAMEOBJ_Init			( stGAMEOBJ* pObj,
								int iniX, int iniY,		    
								int flyW, int flyH,
								int xV, int yV,
								int iniDir,
								int iniLife,
								int colorIdx, int bTransColor );

void GAMEOBJ_Show			( stGAMEOBJ* pObj,
								stDIB* pFlySrcPic, 
								GPDRAWSURFACE* pGDSDest );

//void GAMEOBJ_Move			( stGAMEOBJ* pObj );
void GAMEOBJ_Move			( stGAMEOBJ* pObj, 
								int mode, 
								int targetX, int targetY );

void GAMEOBJ_MoveLoop		( stGAMEOBJ* pObj );
void GAMEOBJ_MoveTo			( stGAMEOBJ* pObj, int relativeX, int relativeY );
void GAMEOBJ_MoveToXY		( stGAMEOBJ* pObj, int absoluteX, int absoluteY );
void GAMEOBJ_ChangeSpeed	( stGAMEOBJ* pObj, int newVX, int newVY );

void GAMEOBJ_CollideScreen	( stGAMEOBJ* pObj );
int  GAMEOBJ_CollideRect	( stGAMEOBJ* pObjS, stGAMEOBJ* pObjT );



//@@MapObject
//-----------------------------------------------------------------------------
typedef struct {

	int		x, y;
	int		w, h;

	int		vx, vy;
	int		dir;

	uchar	clrIdx;
	int		bTrans;

} stGAMEMAP;



void GAMEMAP_InitMember		( stGAMEMAP* pMap );

void GAMEMAP_Init			( stGAMEMAP* pMap,
								int iniX, int iniY,
								int mapW, int mapH,
								int xV, int yV,
								int iniDir,
								int colorIdx, int bTransColor );

void GAMEMAP_Scroll			( stGAMEMAP* pMap );

void GAMEMAP_Show			( stGAMEMAP* pMap,
								stDIB* pMapSrcPic, 
								GPDRAWSURFACE* pGDSDest );



//@@Number
//-----------------------------------------------------------------------------
typedef struct {

	int				sec1;
	int				secM100;
	stGPSYSTIMER	timerM100;

	int				nLimitSec;

	int				scrX, scrY;
	int				tileW, tileH;

	uchar			clrIdx;
	int				bTrans;

} stGAMENUM;



void GAMENUM_InitMember		( stGAMENUM* pNum );
void GAMENUM_Init			( stGAMENUM* pNum,
							   int limitSec,
							   int coordX, int coordY,
							   int numTileW, int numTileH,
							   int colorIdx, int bTransColor );
void GAMENUM_Show			( stGAMENUM* pNum,
							   stDIB* pNumSrcPic,
							   stDIB* pNumBGSrcPic,
							   GPDRAWSURFACE* pGDSDest );

void GAMENUM_TimeStart		( stGAMENUM* pNum );
int  GAMENUM_IsTimeOut		( stGAMENUM* pNum );




#endif//__GAME_OBJ__
