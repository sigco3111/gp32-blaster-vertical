/******************************************************************************
 gpDisplay.h :
 GP32 Display Interface *Header*

 =============================================================================

 * Update: 
   - 
                                                            by klayman@gs
******************************************************************************/


#ifndef __GP_DISPLAY_H__
#define __GP_DISPLAY_H__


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
//#include "gpmm.h"
//#include "gpcomm.h"
//#include "gpnetlib.h"

#include "gpDib.h"



//@@
//-----------------------------------------------------------------------------
#define LCD_W 320
#define LCD_H 240



//@@Macro
//-----------------------------------------------------------------------------

// 8 = 332 --> 기본팔레트일때 설정이 이러한 듯
#define RGB332(r,g,b)  ( ((r>>5)<<5) | ((g>>5)<<2) | (b>>6) )

// 16 = 555X
#define RGB5551(r,g,b) ( (r>>3)<<11 | (g>>3)<<6 | (b>>3)<<1 | (0) )
#define RGB5551BYTE(r,g,b) ( (r)<<11 | (g)<<6 | (b)<<1 | (0) )

#define R5551BYTE(pixel) ( ( pixel >>11 ) &0x1F )
#define G5551BYTE(pixel) ( ( pixel >>6  ) &0x1F )
#define B5551BYTE(pixel) ( ( pixel >>1  ) &0x1F )


// 4bytes align
#define ALIGN4BYTE(val) ( (val+3)&~3 )


//@@
//-----------------------------------------------------------------------------
typedef struct {

	GPDRAWSURFACE	m_gdsSurface[2];	// Priamry & Back Surface
	GPDRAWTAG		m_gdtDrawTag;		// dest 영역

	int				m_nSurfaceCur;		// Back Surface에 해당하는 Surface Idx
	int				m_nSurfaceCount;	// Surface 전체 갯수

	GPDRAWSURFACE*	m_pGDSPri;			// 항상 Pri Suface 포인터 보관 - 그냥 만들어봤음
	GPDRAWSURFACE*	m_pGDSBack;			// 항상 Back Suface 포인터 보관
	
	GP_PALETTEENTRY	m_gpe[256];
	GP_HPALETTE		m_hGP;

} stGPDISPLAY;



//@@ GP Draw Core
//-----------------------------------------------------------------------------
void GD_InitMember		( stGPDISPLAY* pGD );

void GD_Init			( stGPDISPLAY* pGD, int nGPBPP, int* pGPPal );
void GD_Shutdown		( stGPDISPLAY* pGD );

void GD_Flip			( stGPDISPLAY* pGD );

GPDRAWSURFACE* GD_GetBackSurface	( stGPDISPLAY* pGD );
GPDRAWSURFACE* GD_GetPriSurface		( stGPDISPLAY* pGD );


//@@ GP Draw Surface
//-----------------------------------------------------------------------------
int  GDS_Create8		( GPDRAWSURFACE* pGDS, int width, int height );
int  GDS_Delete8		( GPDRAWSURFACE* pGDS );

int	 GDS_FillColor8		( GPDRAWSURFACE* pGDS, 
						  int sX, int sY, int sW, int sH, 
						  uchar colorIdx );

int  GDS_BltRaw8		( GPDRAWTAG* pGDT,
						  uchar* pSrcRaw,
						  int sX, int sY, int rawW, int rawH,
						  GPDRAWSURFACE* pGDSDest, 
						  int dX, int dY, int dW, int dH,
						  uchar clrKeyIdx,
						  int bClrKey );

int  GDS_Blt8			( GPDRAWTAG* pGDT,
						  GPDRAWSURFACE* pGDSSrc,  
						  int sX, int sY,
						  GPDRAWSURFACE* pGDSDest, 
						  int dX, int dY,
						  uchar clrKeyIdx,
						  int bClrKey );

int  GDS_Blt8WH			( GPDRAWTAG* pGDT,
						  GPDRAWSURFACE* pGDSSrc, 
						  int sX, int sY, int sW, int sH,
						  GPDRAWSURFACE* pGDSDest, 
						  int dX, int dY, 
						  uchar clrKeyIdx,
						  int bClrKey );


//@@
int	 GDS_DIBDraw8		( stDIB* pDib, 
						  int sX, int sY,
						  GPDRAWSURFACE* pGDS, 
						  int dX, int dY,
		  				  uchar clrKeyIdx,
						  int bClrKey );

int  GDS_DIBDraw8WH		( stDIB* pDib, 
						  int sX, int sY, int sW, int sH,
						  GPDRAWSURFACE* pGDS, 
						  int dX, int dY,
						  uchar clrKeyIdx,
						  int bClrKey );



//int	 GDS_DIBDrawPixel8	( stDIB* pDib, 
//					      int sX, int sY,
//						  GPDRAWSURFACE* pGDS, 
//						  int dX, int dY, int dW, int dH );



//@@ GP Draw Palette
//-----------------------------------------------------------------------------
void GDP_Init	( stGPDISPLAY* pGD, GP_PALETTEENTRY* pGPEIn );

void GDP_Create	( GP_HPALETTE* pGP, GP_PALETTEENTRY* pGPEIn );

int  GDP_Delete	( GP_HPALETTE* pGP );

int  GDP_Attach	( GP_HPALETTE* pGP );

void GDP_SetPalEntry( GP_PALETTEENTRY* pGPE, int index, int r, int g, int b );

void GDP_GetPalEntryDIB8( stDIB* pDib8, GP_PALETTEENTRY* pGPE );

void GDP_Rotate	( GP_PALETTEENTRY* pGPEIn, int idxSt, int count );

void GDP_Bright	( GP_PALETTEENTRY* pGPEOrg, int nBr );


#endif//__GP_DISPLAY_H__
