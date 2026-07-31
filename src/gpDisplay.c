

#include "gpDisplay.h"



//@@
//-----------------------------------------------------------------------------
void GD_InitMember	( stGPDISPLAY* pGD )
{

	memset( pGD, 0, sizeof(stGPDISPLAY) );
	
}// end of GD_InitMember()


//@@
//-----------------------------------------------------------------------------
void GD_Init ( stGPDISPLAY* pGD, int nGPBPP, int* pGPPal )
{
	int i=0;

	//// 8,16bit mode setting
	pGD->m_nSurfaceCount = GpGraphicModeSet( nGPBPP, pGPPal );
	i = GpLcdSurfaceGet( &pGD->m_gdsSurface[0], 0 );   
	i = GpLcdSurfaceGet( &pGD->m_gdsSurface[1], 1 );
	GpSurfaceSet( &pGD->m_gdsSurface[0] );

	//	// 옵션 - default로 lcd가 켜져있으므로 이 라인은 코멘트 가능	
	//	if ( !(GPC_LCD_ON_BIT & GpLcdStatusGet()) ) 
	//	{
	//		GpLcdEnable(); 
	//	}

    pGD->m_nSurfaceCur = 1;

	pGD->m_pGDSPri  = &( pGD->m_gdsSurface[ 0 ] );	
	pGD->m_pGDSBack = &( pGD->m_gdsSurface[ 1 ] );	

}// end of GD_Init()


//@@
//-----------------------------------------------------------------------------
void GD_Shutdown ( stGPDISPLAY* pGD )
{

	memset( pGD, 0, sizeof(stGPDISPLAY) );	

}// end of GD_Shutdown()


//@@
//-----------------------------------------------------------------------------
void GD_Flip ( stGPDISPLAY* pGD )
{
	// Pri surface 보관
	pGD->m_pGDSPri = &( pGD->m_gdsSurface[ pGD->m_nSurfaceCur ] );	

	// flipping
	GpSurfaceFlip( &pGD->m_gdsSurface[ pGD->m_nSurfaceCur++ ] );
	pGD->m_nSurfaceCur &= 0x01;

	// Back surface 보관
	pGD->m_pGDSBack = &( pGD->m_gdsSurface[ pGD->m_nSurfaceCur ] );

}// end of GD_Flip()


//@@
//-----------------------------------------------------------------------------
GPDRAWSURFACE* GD_GetBackSurface( stGPDISPLAY* pGD )
{
	return &( pGD->m_gdsSurface[ pGD->m_nSurfaceCur ] );
}

GPDRAWSURFACE* GD_GetPriSurface( stGPDISPLAY* pGD )
{
	int nPri = pGD->m_nSurfaceCur++;
	nPri &= 0x01;
	return &( pGD->m_gdsSurface[ nPri ] );
}



//@@GDS
//-----------------------------------------------------------------------------
int GDS_Create8 ( GPDRAWSURFACE* pGDS, int width, int height )
{
	int w = 0;
	int h = 0;

	// pGDS는 변수의 주소값. NULL 이면 안된다.
	if( pGDS == NULL ) 
	{
		return FALSE;
	}

	// 초기화
	gp_str_func.memset( pGDS, 0, sizeof(GPDRAWSURFACE) );

	// 반드시 4바이트 정렬이 되어야 한다고 함. 그래도 했음.	
	pGDS->buf_w = width;
	pGDS->buf_h = height;
	w = ALIGN4BYTE( width );
	h = ALIGN4BYTE( height );

	
//	// offscreen 생성 (1) 있는 함수 이용
//	return GpMemSurfaceGet( pGDS );

	// offscreen 생성 (2) 시스템 메모리 잡기
	pGDS->ptbuffer = (uchar *)gp_mem_func.malloc( w*h );
	if( pGDS->ptbuffer != NULL )
	{
		pGDS->o_buffer = pGDS->ptbuffer;
		return TRUE;
	}
	else
		return FALSE;

	//return TRUE;
}// end of GDS_Create()


//@@
//-----------------------------------------------------------------------------
int GDS_Delete8 ( GPDRAWSURFACE* pGDS )
{
	// pGDS는 변수의 주소값. NULL 이면 안된다.
	if( pGDS == NULL ) 
	{
		return FALSE;
	}

	// (1)
	// GpMemSurfaceGet() 로 생성했을 경우는 뭘 해야할지 잘 모르겠음.
	// 냅둬도 되나? 
	//return TRUE;

	// (2)
	// malloc으로 gds를 만들었을 때만 메모리를 해제
	if( pGDS->ptbuffer != NULL )
	{
		gp_mem_func.free( pGDS->ptbuffer );
		pGDS->ptbuffer = NULL;
		pGDS->o_buffer = NULL;

		return TRUE;
	}

	return TRUE;
}// end of GDS_Delete()


//@@
//-----------------------------------------------------------------------------
int GDS_FillColor8( GPDRAWSURFACE* pGDS, 
				    int sX, int sY, int sW, int sH, 
				    uchar colorIdx )
{
	return GpRectFill( NULL, pGDS, 
						sX, sY, sW, sH,
						colorIdx );

}// end of GDS_FillColor8()


//@@
//-----------------------------------------------------------------------------
int  GDS_BltRaw8		( GPDRAWTAG* pGDT,
						  uchar* pSrcRaw,
						  int sX, int sY, int rawW, int rawH,
						  GPDRAWSURFACE* pGDSDest, 
						  int dX, int dY, int dW, int dH,
						  uchar clrKeyIdx,
						  int bClrKey )
{

	if( bClrKey )
	{
		return GpTransBlt(	pGDT, 
							pGDSDest, 
							dX, dY, dW, dH, 
							pSrcRaw, 
							sX, sY, rawW, rawH,
							clrKeyIdx );
	}
	else
	{
		return GpBitBlt(	pGDT, 
							pGDSDest, 
							dX, dY, dW, dH, 
							pSrcRaw, 
							sX, sY, rawW, rawH );

	}
	
}// end of GDS_BltImage8()


//@@
//-----------------------------------------------------------------------------
int  GDS_Blt8			( GPDRAWTAG* pGDT,
						  GPDRAWSURFACE* pGDSSrc, 
						  int sX, int sY,
						  GPDRAWSURFACE* pGDSDest, 
						  int dX, int dY, 
						  uchar clrKeyIdx,
						  int bClrKey )
{

	return GDS_Blt8WH( pGDT,
					   pGDSSrc, 
					   sX, sY, pGDSSrc->buf_w, pGDSSrc->buf_h,
					   pGDSDest, 
					   dX, dY,
					   clrKeyIdx,
					   bClrKey );

// old
//	if( bClrKey )
//	{
//		return GpTransBlt(	pGDT, 
//							pGDSDest, 
//							dX, dY,
//							pGDSSrc->buf_w, pGDSSrc->buf_h,
//							pGDSSrc->ptbuffer, 
//							sX, sY,
//							pGDSSrc->buf_w, pGDSSrc->buf_h,
//							clrKeyIdx );
//	}
//	else
//	{
//		return GpBitBlt(	pGDT, 
//							pGDSDest, 
//							dX, dY, 
//							pGDSSrc->buf_w, pGDSSrc->buf_h,
//							pGDSSrc->ptbuffer, 
//							sX, sY,
//							pGDSSrc->buf_w, pGDSSrc->buf_h );
//	}
	
}// end of GDS_Blt8


//@@
//-----------------------------------------------------------------------------
int  GDS_Blt8WH			( GPDRAWTAG* pGDT,
						  GPDRAWSURFACE* pGDSSrc, 
						  int sX, int sY, int sW, int sH,
						  GPDRAWSURFACE* pGDSDest, 
						  int dX, int dY, 
						  uchar clrKeyIdx,
						  int bClrKey )
{

	if( bClrKey )
	{
		return GpTransBlt(	pGDT, 
							pGDSDest, 
							dX, dY,
							pGDSSrc->buf_w, pGDSSrc->buf_h,
							pGDSSrc->ptbuffer, 
							sX, sY,
							sW, sH,
							clrKeyIdx );
	}
	else
	{
		return GpBitBlt(	pGDT, 
							pGDSDest, 
							dX, dY, 
							pGDSSrc->buf_w, pGDSSrc->buf_h,
							pGDSSrc->ptbuffer, 
							sX, sY,
							sW, sH );
	}
	
}// end of GDS_Blt8




//@@GDS_DIB
//-----------------------------------------------------------------------------
// GDS_DIBDraw8()
// : 
//-----------------------------------------------------------------------------
int GDS_DIBDraw8( stDIB* pDib, 
				  int sX, int sY,
				  GPDRAWSURFACE* pGDS, 
				  int dX, int dY,
				  uchar clrKeyIdx,
				  int bClrKey )

{
	int imgWFix = (pDib->m_pInfoHeader->biWidth) +3&~3;
	int imgHFix = (pDib->m_pInfoHeader->biHeight)+3&~3;
	int imgW	= (pDib->m_pInfoHeader->biWidth);
	int imgH	= (pDib->m_pInfoHeader->biHeight);

/*
	// 보통 그림을 로딩한 경우
	return GDS_BltRaw8( NULL, 

							pDib->m_pBits, 
							sX, sY, imgWFix, imgH, 
							
					        pGDS, 
							dX, dY, imgW, imgH, 
							
							clrKeyIdx, bClrKey ); 
*/	
	// GP에 맞는상태로 만들어 그림을 로딩한 경우
	return GDS_BltRaw8( NULL, 

							pDib->m_pBits, 
							sX, sY, imgH, imgW, 
							
					        pGDS, 
							dX, dY, imgH, imgW, 
							
							clrKeyIdx, bClrKey ); 

}// end of GDP_DIBDraw8()


//-----------------------------------------------------------------------------
// GDS_DIBDraw8WH()
// : 
//-----------------------------------------------------------------------------
int GDS_DIBDraw8WH( stDIB* pDib, 
				  int sX, int sY, int sW, int sH,
				  GPDRAWSURFACE* pGDS, 
				  int dX, int dY,
				  uchar clrKeyIdx,
				  int bClrKey )
				  
{
	int imgWFix = (pDib->m_pInfoHeader->biWidth) +3&~3;
	int imgHFix	= (pDib->m_pInfoHeader->biHeight)+3&~3;
	int imgW	= (pDib->m_pInfoHeader->biWidth);
	int imgH	= (pDib->m_pInfoHeader->biHeight);

/*
	return GDS_BltRaw8( NULL, 

							pDib->m_pBits, 
							sX, sY, imgWFix, imgH, 
							
					        pGDS, 
							dX, dY, sW, sH, 
							
							clrKeyIdx, bClrKey ); 
*/
	return GDS_BltRaw8( NULL, 

							pDib->m_pBits, 
							sX, sY, imgH, imgW, 
							
					        pGDS, 
							dX, dY, sW, sH,
							
							clrKeyIdx, bClrKey ); 
	
}// end of GDP_DIBDraw8WH()



//@@
//-----------------------------------------------------------------------------
// GDS_DIBDrawPixel8()                  ** 8bit only **
// : Draw Bitmap with 'SetPixel()'
//-----------------------------------------------------------------------------
//int GDS_DIBDrawPixel8( stDIB* pDib, 
//			             int sX, int sY,
//			             GPDRAWSURFACE* pGDS, 
//			             int dX, int dY, int dW, int dH )
//{
//	static int x, y;
//	static uchar pixel = 0;
//
//	int imgW = (pDib->m_pInfoHeader->biWidth) +3&~3;
//	int imgH = (pDib->m_pInfoHeader->biHeight)+3&~3;
//
//	int destW = sX + dW;
//	int destH = sY + dH;
//
//	uchar* gds = pGDS->ptbuffer;
//	int gdsW = pGDS->buf_w;
//	int gdsH = pGDS->buf_h;
//
////	if( dX < 0 ) return FALSE;
////	if( dY < 0 ) return FALSE;
//	if( dX > imgW ) return FALSE;
//	if( dY > imgH ) return FALSE;
//	if( dW > imgW ) return FALSE;
//	if( dH > imgH ) return FALSE;
//
//	for( y=sY; y<destH; y++ )
//	{
//		for( x=sX; x<destW; x++ )
//		{
//			pixel = pDib->m_pBits[ imgW*(y)+x ];
//
//			gds[ imgW*(y)+x ] = pixel;
//		}
//	}
//
//
//	return TRUE;
//}// end of GDP_DIBDrawPixel8()




////-----------------------------------------------------------------------------
//// DIB_DrawPixel24()                  ** 24bit only **
//// : Draw Bitmap with 'SetPixel()'
////-----------------------------------------------------------------------------
//int DIB_DrawPixel24( stDIB* pDib, HDC hDC, int stx, int sty )
//{
//	int r,g,b;
//	int x, y;
//
//	int oneline	= (pDib->pInfoHeader->biWidth*3 ) +3&~3;
//	int height	= (pDib->pInfoHeader->biHeight);
//
//
//	for( y=0; y<height; y++ )
//	{
//		for( x=0; x<oneline; x+=3 )
//		{
//			b = pDib->pBits[ (oneline*y) + x    ];
//			g = pDib->pBits[ (oneline*y) + x +1 ];
//			r = pDib->pBits[ (oneline*y) + x +2 ];
//
//			SetPixel( hDC, x/3 +stx, height-y +sty, RGB(r,g,b) );
//		}
//	}
//
//	return TRUE;
//}


//##GDP
//@@ GDP_Create() + CDP_Attach() --> make
//-----------------------------------------------------------------------------
void GDP_Init( stGPDISPLAY* pGD, GP_PALETTEENTRY* pGPEIn )
{
	GDP_Create( &pGD->m_hGP, pGPEIn );
	GDP_Attach( &pGD->m_hGP );

}// end of GDP_Init()


//@@
//-----------------------------------------------------------------------------
void GDP_Create( GP_HPALETTE* pGP, GP_PALETTEENTRY* pGPEIn )
{

	*pGP = GpPaletteCreate( 256, pGPEIn );

}// end of GDP_Create()


//@@
//-----------------------------------------------------------------------------
int GDP_Delete( GP_HPALETTE* pGP )
{
	
	return GpPaletteDelete( *pGP );

}// end of GDP_Delete()


//@@
//-----------------------------------------------------------------------------
int GDP_Attach( GP_HPALETTE* pGP )
{
	GpPaletteSelect( *pGP );
	GpPaletteRealize();

	return TRUE;
}// end of GDP_Attach()


//@@
//-----------------------------------------------------------------------------
void GDP_SetPalEntry( GP_PALETTEENTRY* pGPE, int index, int r, int g, int b )
{
	pGPE[ index ] = RGB5551( r,g,b );

}// end of GDP_SetPalEntry()


//@@
//-----------------------------------------------------------------------------
void GDP_GetPalEntryDIB8( stDIB* pDib8, GP_PALETTEENTRY* pGPE )
{
	ubyte r,g,b;
	int i;

	for( i=0; i<256; i++ )
	{
		r = pDib8->m_pPal[i].rgbRed;
		g = pDib8->m_pPal[i].rgbGreen;
		b = pDib8->m_pPal[i].rgbBlue;

		//pGPE[ i ] = RGB5551( r,g,b );
		GDP_SetPalEntry( pGPE, i, r,g,b );
	}

}// end of GDP_GetPalEntryDIB8()


//@@
//-----------------------------------------------------------------------------
void GDP_Rotate( GP_PALETTEENTRY* pGPEIn, int idxSt, int count )
{

// --> gpgraphic.h
// typedef unsigned short GP_PALETTEENTRY;

	static GP_PALETTEENTRY gpeTemp[256];

	gp_str_func.memcpy( gpeTemp, &pGPEIn[idxSt], 2*count );

	GpPaletteEntryChange( idxSt+1, count-1, &gpeTemp[0],       0 );	
	GpPaletteEntryChange( idxSt,         1, &gpeTemp[count-1], 0 );	

	gp_str_func.memcpy( &pGPEIn[idxSt+1], &gpeTemp[0],       2*(count-1) );
	gp_str_func.memcpy( &pGPEIn[idxSt],   &gpeTemp[count-1], 2*1         );

}// end of GDP_Rotate()


//@@
// 32단계지원
//-----------------------------------------------------------------------------
void GDP_Bright( GP_PALETTEENTRY* pGPEOrg, int nBr )
{

// --> gpgraphic.h
// typedef unsigned short GP_PALETTEENTRY;

	static GP_PALETTEENTRY gpeTemp[256];
	static GP_HPALETTE	   hGPTemp;

	static int i = 0;

	static ushort r=0,g=0,b=0;


	if( nBr < -31 )  nBr = -31;
	if( nBr >  31 )  nBr =  31;


	gp_str_func.memcpy( gpeTemp, pGPEOrg, 2*256 );


	for( i=0; i<256; i++ )
	{
		r = R5551BYTE( pGPEOrg[i] );
		g = G5551BYTE( pGPEOrg[i] );
		b = B5551BYTE( pGPEOrg[i] );

		if( nBr > 0 )
		{
			r = r + ( nBr );
			g = g + ( nBr );
			b = b + ( nBr );

			if( r > 31 ) r = 31;
			if( g > 31 ) g = 31;
			if( b > 31 ) b = 31;
		}
		else
		if( nBr < 0 )
		{
			r = r * (31+nBr) >>5;
			g = g * (31+nBr) >>5;
			b = b * (31+nBr) >>5;

			if( r < 0 ) r = 0;
			if( g < 0 ) g = 0;
			if( b < 0 ) b = 0;
		}

		gpeTemp[i] = RGB5551BYTE(r,g,b);
	}

	GDP_Create( &hGPTemp, gpeTemp );
	GDP_Attach( &hGPTemp );


}// end of GDP_Bright()

