
#ifndef __GAME_BASE__
#define __GAME_BASE__



//@@GamePic / 10°³
//-----------------------------------------------------------------------------
typedef struct {

	stDIB	map1;
	stDIB	map2;

	stDIB	player;
	stDIB	playerL;
	stDIB	playerR;

	stDIB	playerOut;

	stDIB	bullet;
	stDIB	timeNum;
	stDIB	timeNumBG;

	stDIB	timeAlert; 

} stGAMEPIC;


//@@GamePic Load List 10°³
//-----------------------------------------------------------------------------
typedef struct {

	char* szMap1;		
	char* szMap2;		

	char* szPlayer;		
	char* szPlayerL;	
	char* szPlayerR;	

	char* szPlayerOut;	

	char* szBullet;		
	char* szTimeNum;	
	char* szTimeNumBG;	

	char* szTimeAlert;	

} stGAMEPIC_LOADLIST;


//@@GameSound
//-----------------------------------------------------------------------------
typedef struct {

	stGPPCM			bgm;
	stGPPCM			efx;

} stGAMESND;


//@@GameSound Load List
//-----------------------------------------------------------------------------
typedef struct {

	char* szBgm;	
	char* szEfx;	

} stGAMESND_LOADLIST;


//@@
//-----------------------------------------------------------------------------

// pic
void GAMEPIC_InitMember	( stGAMEPIC* pPic );
void GAMEPIC_Load		( stGAMEPIC* pPic, 
						  stGAMEPIC_LOADLIST* pPicList );
void GAMEPIC_Delete		( stGAMEPIC* pPic );


// sound
void GAMESND_InitMember	( stGAMESND* pSnd );
void GAMESND_Load		( stGAMESND* pSnd, 
						  stGAMESND_LOADLIST* pSndList );
void GAMESND_Delete		( stGAMESND* pSnd );




#endif//__GAME_BASE__
