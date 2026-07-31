/******************************************************************************
 gpPCM.h :
 GP32 PCM Sound Interface *Header*

 =============================================================================

 * Update: 
   - 
                                                            by klayman@gs
******************************************************************************/

/*
*/

#ifndef __GP_PCM_H__
#define __GP_PCM_H__



//@@
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <math.h>

#include "gpdef.h"
#include "gpstdio.h"
#include "gpstdlib.h"
//#include "gpgraphic.h"
//#include "gpfont.h"
#include "gpmm.h"
//#include "gpcomm.h"
//#include "gpnetlib.h"



//@@
//-----------------------------------------------------------------------------



//@@
//-----------------------------------------------------------------------------
typedef struct {
	
	ushort* m_pSefData;
	int		m_nSize;

} stGPPCM;


//@@
//-----------------------------------------------------------------------------
void GPCM_Init			( PCM_SR sr, PCM_BIT bit );
void GPCM_Shutdown		( void );

void GPCM_InitMember	( stGPPCM* pGPCM );

int  GPCM_LoadSef		( stGPPCM* pGPCM, const char* szSefFile );
int	 GPCM_LoadRaw		( stGPPCM* pGPCM, ushort* pSefDataIn, int nSize );
void GPCM_Delete		( stGPPCM* pGPCM );

int	 GPCM_Play			( stGPPCM* pGPCM, int bLoop );
void GPCM_PlayOnly		( stGPPCM* pGPCM );
void GPCM_Stop			( stGPPCM* pGPCM );
void GPCM_StopAll		( void );




#endif//__GP_PCM_H__

