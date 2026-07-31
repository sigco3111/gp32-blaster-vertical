
//@@ Include - Core
//-----------------------------------------------------------------------------
#include "gpstdlib.h"
#include "gpstdio.h"

#include "gpDisplay.h"
#include "gpInput.h"
#include "gpPCM.h"
#include "gpOSD.h"



#include "GameBase.h"



//##
//@@---------------------------------------------------------------------------
void GAMEPIC_InitMember( stGAMEPIC* pPic )
{
	gp_str_func.memset( pPic, 0, sizeof(stGAMEPIC) );

}// end of GAMEPIC_InitMember()


//@@---------------------------------------------------------------------------
void GAMEPIC_Load( stGAMEPIC* pPic, 
				    stGAMEPIC_LOADLIST* pPicList )
{

	if( pPicList->szMap1 )
	DIB_LoadFile( &pPic->map1,      pPicList->szMap1      );

	if( pPicList->szMap2 )
	DIB_LoadFile( &pPic->map2,      pPicList->szMap2      );

	if( pPicList->szPlayer )
	DIB_LoadFile( &pPic->player,    pPicList->szPlayer    );

	if( pPicList->szPlayerL )
	DIB_LoadFile( &pPic->playerL,   pPicList->szPlayerL   );

	if( pPicList->szPlayerR )
	DIB_LoadFile( &pPic->playerR,   pPicList->szPlayerR   );

	if( pPicList->szPlayerOut )
	DIB_LoadFile( &pPic->playerOut, pPicList->szPlayerOut );


	if( pPicList->szBullet )
	DIB_LoadFile( &pPic->bullet,    pPicList->szBullet    );


	if( pPicList->szTimeNum )
	DIB_LoadFile( &pPic->timeNum,   pPicList->szTimeNum   );

	if( pPicList->szTimeNumBG )
	DIB_LoadFile( &pPic->timeNumBG, pPicList->szTimeNumBG );


	if( pPicList->szTimeAlert )
	DIB_LoadFile( &pPic->timeAlert, pPicList->szTimeAlert );

}// end of GAMEPIC_Load()



//@@---------------------------------------------------------------------------
void GAMEPIC_Delete( stGAMEPIC* pPic )
{
	DIB_Delete( &pPic->map1      );
	DIB_Delete( &pPic->map2      );
	DIB_Delete( &pPic->player    );
	DIB_Delete( &pPic->playerL   );
	DIB_Delete( &pPic->playerR   );
	DIB_Delete( &pPic->playerOut );

	DIB_Delete( &pPic->bullet    );

	DIB_Delete( &pPic->timeNum   );
	DIB_Delete( &pPic->timeNumBG );

	DIB_Delete( &pPic->timeAlert );

}// end of GAMEPIC_Unload()



//##
//@@---------------------------------------------------------------------------
void GAMESND_InitMember( stGAMESND* pSnd )
{
	gp_str_func.memset( pSnd, 0, sizeof(stGAMESND) );

}// end of GAMESND_InitMember()


//@@---------------------------------------------------------------------------
void GAMESND_Load( stGAMESND* pSnd, 
				    stGAMESND_LOADLIST* pSndList )
{

	if( pSndList->szBgm )
	GPCM_LoadSef( &pSnd->bgm, pSndList->szBgm );

	if( pSndList->szEfx )
	GPCM_LoadSef( &pSnd->efx, pSndList->szEfx );

}// end of GAMESND_Load()


//@@---------------------------------------------------------------------------
void GAMESND_Delete( stGAMESND* pSnd )
{
	GPCM_Stop( &pSnd->bgm );
	GPCM_Stop( &pSnd->efx );

	GPCM_Delete( &pSnd->bgm );
	GPCM_Delete( &pSnd->efx );

}// end of GAMESND_Unload()



