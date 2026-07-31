/*************************************************************************
 gpDib.h

 * 현재는 8비트 컬러만 고려했음.
 * 16,24비트는 당분간 테스트도 안해볼 것임.
 * 회전때문에 짜증나서 아얘 회전해서 넣는걸 기본방식으로 채택
   --> 위아래 뒤집기 + 시계방향90도
*************************************************************************/


#ifndef __GP_DIB_H__
#define __GP_DIB_H__



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gpdef.h"
#include "gpstdio.h"
#include "gpstdlib.h"
#include "gpgraphic.h"
#include "gpfont.h"


typedef struct { 
  word    bfType; 
  dword   bfSize; 
  word    bfReserved1; 
  word    bfReserved2; 
  dword   bfOffBits; 
} GPBITMAPFILEHEADER, *PGPBITMAPFILEHEADER; 


typedef struct {
  dword  biSize; 
  long   biWidth; 
  long   biHeight; 
  word   biPlanes; 
  word   biBitCount; 
  dword  biCompression; 
  dword  biSizeImage; 
  long   biXPelsPerMeter; 
  long   biYPelsPerMeter; 
  ulong  biClrUsed; 
  ulong  biClrImportant; 

} GPBITMAPINFOHEADER, *PGPBITMAPINFOHEADER; 


typedef struct {
  ubyte    rgbBlue; 
  ubyte    rgbGreen; 
  ubyte    rgbRed; 
  ubyte    rgbReserved; 
} GPRGBQUAD, *PGPRGBQUAD; 




// DIB structure

typedef struct {

	PGPBITMAPINFOHEADER	m_pInfoHeader;
	PGPRGBQUAD			m_pPal;
	uchar*				m_pBits;

} stDIB;



// DIB
int		DIB_InitMember	( stDIB* pDib );

int		DIB_Create		( stDIB* pDib );
int		DIB_Delete		( stDIB* pDib );

int		DIB_LoadFile	( stDIB* pDib, const char *szFile );

int		DIB_Normalize8	( stDIB* pDib8 );
int		DIB_Mirror8		( stDIB* pDib8 );
int		DIB_Rotate8		( stDIB* pDib8 );


#define DIB_IsEmpty(pDib)   ( ((pDib)->m_pBits) ? 0:1 )

#define DIB_GetWidth(pDib)  ( (pDib)->m_pInfoHeader->biWidth  )
#define DIB_GetHeight(pDib) ( (pDib)->m_pInfoHeader->biHeight )




#endif//__GP_DIB_H__

