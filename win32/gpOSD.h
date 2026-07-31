/******************************************************************************
  gpOSD.h
  ===========================================================================
  GP32 On-Screen-Display / Header


  [] Update	
    * 2002.10.07 - 최초 작업
                                                                by klayman@gs
******************************************************************************/


#ifndef __GP_OSD_H__
#define __GP_OSD_H__


//@@
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "gpdef.h"
#include "gpstdio.h"
#include "gpstdlib.h"
#include "gpgraphic.h"
#include "gpfont.h"


#include "gpSysTimer.h"
#include "gpDisplay.h"
#include "gpInput.h"


//@@
//=============================================================================
#define _USE_OSD

#define OSD_W			100
#define OSD_H			40

#define OSD_COLOR1	    0                   //RGB332(0,0,0)
#define OSD_TEXT_COLOR1 0   //(0,0,0)       //RGB332(255,255,255)
#define OSD_TEXT_COLOR2	215 //(255,255,255) //RGB332(0,0,255)


//@@
//=============================================================================
typedef struct 
{
	GPDRAWSURFACE m_gdsPanel;

	stGPSYSTIMER  m_gstFPS;

	stGPINPUT*	  m_pGIRef;

	int			  m_bShow;

} stGPOSD;



//@@
//=============================================================================
void  GOSD_Create		( stGPOSD* pGO, stGPINPUT* pGIRef,
						  int bStartOn  );
				
void  GOSD_Shutdown		( stGPOSD* pGO );
		
void  GOSD_Show			( stGPOSD* pGO, GPDRAWSURFACE* pGDS );

#endif//__GP_OSD_H__
