/*************************************************************************
 gpDib.c

*************************************************************************/

#include "gpDib.h"



//@@
//-----------------------------------------------------------------------------
// DIB_Create()
//-----------------------------------------------------------------------------
int	DIB_Create( stDIB* pDib )
{
	if( pDib == NULL ) 
		return FALSE;

	pDib->m_pInfoHeader		= NULL;
	pDib->m_pPal			= NULL;
	pDib->m_pBits			= NULL;


	return TRUE;
}// end of DIB_Create()


//@@
//-----------------------------------------------------------------------------
// DIB_InitMember()
//-----------------------------------------------------------------------------
int	DIB_InitMember( stDIB* pDib )
{
	pDib->m_pInfoHeader		= NULL;
	pDib->m_pPal			= NULL;
	pDib->m_pBits			= NULL;

	return TRUE;
}// end of DIB_InitMember()


//@@
//-----------------------------------------------------------------------------
// DIB_Delete()
//-----------------------------------------------------------------------------
int	DIB_Delete( stDIB* pDib )
{

	if( pDib == NULL ) 
		return FALSE;

	// 선두
	if( pDib->m_pInfoHeader != NULL ) {

		gp_mem_func.free( pDib->m_pInfoHeader );

		pDib->m_pInfoHeader = NULL;

		pDib->m_pPal		= NULL;

		pDib->m_pBits		= NULL;
	}

	return TRUE;
}// end of DIB_Delete()




//@@
//-----------------------------------------------------------------------------
// DIB_LoadFile()
// 8, 24비트 BMP 파일을 읽는다.
//-----------------------------------------------------------------------------
int DIB_LoadFile ( stDIB* pDib, const char *szFileName )
{

	ERR_CODE			err_code;
	F_HANDLE			hFile			= 0 ;
	ulong				nReadCount;

	uchar*				pRealData		= NULL;
	ulong				nRealSize		= 0;

	GPBITMAPFILEHEADER	FileHeader;
	PGPBITMAPINFOHEADER	pInfoHeader		= NULL;
	PGPRGBQUAD			pPal			= NULL;
	uchar*				pBits			= NULL;

	int					nColorUsed		= 0;
	dword				dwTableSize		= 0;


//------------------------------> Sys_Init()
//	// SMC 제어 초기화
//	GpFatInit();
//
//	// 기준Path 세팅 --> 이 경우는 상대경로
//	GpRelativePathSet( "gp:\\game" );


	//// File Open

	err_code = GpFileOpen( szFileName, OPEN_R, &hFile );

	if( err_code != SM_OK )
	{
		//QuitBox( "DIB_Load(): 파일 열기 실패" );
		return FALSE;
	}


	//// BitmapFileHeader 읽기

	// 왜 이방법이 안되서 결국...
	//GpFileRead( hFile, &FileHeader, sizeof(GPBITMAPFILEHEADER), &nReadCount );
	GpFileRead( hFile, &FileHeader.bfType,      sizeof(word),  &nReadCount );
	GpFileRead( hFile, &FileHeader.bfSize,      sizeof(dword), &nReadCount );
	GpFileRead( hFile, &FileHeader.bfReserved1, sizeof(word),  &nReadCount );
	GpFileRead( hFile, &FileHeader.bfReserved2, sizeof(word),  &nReadCount );
	GpFileRead( hFile, &FileHeader.bfOffBits,   sizeof(dword), &nReadCount );

	if( FileHeader.bfType != 0x4d42 ) 
	{
		//QuitBox( "DIB_LoadFile(): 정상적인 비트맵 파일이 아님" );
		return FALSE;
	}


	//// BitmapInfo + Palette 읽기

	nRealSize = FileHeader.bfSize - sizeof(GPBITMAPFILEHEADER);

	pRealData = (uchar *) gp_mem_func.malloc( nRealSize );
	if( pRealData == NULL )
	{
		//QuitBox( "DIB_LoadFile(): 메모리 잡기 실패!" );
		return FALSE;
	}

	// ...그런데 이 방법은 왜 또 그냥되냐고 -_-a
	GpFileRead( hFile, pRealData, nRealSize, &nReadCount );


	//// File Close

	GpFileClose( hFile );


	//// BitmapInfo, Palette 메모리 위치 지정

	pInfoHeader	= (PGPBITMAPINFOHEADER)( pRealData );
	pPal		= (PGPRGBQUAD)         ( pRealData + pInfoHeader->biSize );



	//// 실제 Pixel Data 읽기

	// 'biSizeImage' 수정하기
	if( pInfoHeader->biSizeImage == 0 ) 
	{
		pInfoHeader->biSizeImage
			= ( (pInfoHeader->biWidth*(pInfoHeader->biBitCount >>3))+3 &~3 )
			  * pInfoHeader->biHeight;
	}

	// 'biBitCount' 수정하기
	if(    ( pInfoHeader->biClrUsed == 0 ) 
		&& ( pInfoHeader->biBitCount <= 8 ) )
	{
		pInfoHeader->biClrUsed = 1 << pInfoHeader->biBitCount;
	}


	// 이제부터 제대로 읽는다.
	switch( pInfoHeader->biBitCount )
	{//switch

		//// 8bit
		case  8:
		{
			nColorUsed  = pInfoHeader->biClrUsed;
			dwTableSize = nColorUsed * sizeof(GPRGBQUAD);
			pBits	= (uchar *)( pRealData + pInfoHeader->biSize + dwTableSize );

			pDib->m_pInfoHeader	= pInfoHeader;
			pDib->m_pPal		= pPal;
			pDib->m_pBits		= pBits;

			return TRUE;
		} break;

		//// 24bit
		case 24:
		{
			pBits = (uchar *)( pRealData + pInfoHeader->biSize );
		
			pDib->m_pInfoHeader	= pInfoHeader;
			pDib->m_pPal		= pPal;		// -_-a
			pDib->m_pBits		= pBits;

			return TRUE;
		} break;

		//// not 8, 24 bit
		default:
		{
			//QuitBox( "8,24비트 컬러 비트맵 파일만 지원됨" );
			return FALSE;
		} break;

	}//switch


	return TRUE;
}// end of DIB_LoadFile()


//@@
//-----------------------------------------------------------------------------
// DIB_Mirror8() + DIB_Rotate8()
// ** 8비트 전용
//-----------------------------------------------------------------------------
int DIB_Normalize8( stDIB* pDib8 )
{
	unsigned int heapSize = 0;
	int x=0, y=0;
	int imgOrgW=0, imgOrgH=0;
	int imgDstW=0, imgDstH=0;
	uchar *pOrg=NULL,*pDst=NULL;

	heapSize = gp_mem_func.availablemem();      

	imgOrgW = (pDib8->m_pInfoHeader->biWidth) +3&~3;
	imgOrgH = (pDib8->m_pInfoHeader->biHeight);

	imgDstW = (pDib8->m_pInfoHeader->biWidth);
	imgDstH = (pDib8->m_pInfoHeader->biHeight)+3&~3;


	pOrg = pDib8->m_pBits;
	pDst = (uchar *) gp_mem_func.malloc( 
//		                           pDib8->m_pInfoHeader->biSizeImage );
		                           imgDstW * imgDstH );

	for( y=0; y<imgOrgH; y++ )
	for( x=0; x<imgOrgW; x++ )
	{
		pDst[ imgDstH*x + (imgDstH-1-y) ] = pOrg[ imgOrgW*(imgOrgH-y-1)+x ];
		//pDst[ imgOrgH*x + (imgOrgH-1-y) ] = pOrg[ imgOrgW*(y)+x ];
	}


	// 에뮬레이터에서 오류, 기계에선 잘됨.
	//gp_str_func.memcpy( pOrg, pBuf, pDib8->m_pInfoHeader->biSizeImage );
	

	for( y=0; y<imgOrgH; y++ )
	for( x=0; x<imgOrgW; x++ )
	{
		pOrg[ imgOrgW*y+x ] = pDst[ imgOrgW*y+x ];
	}
	

	if( pDst != NULL )
	{
		gp_mem_func.free( pDst );
		pDst = NULL;
	}

	return TRUE;
}// DIB_Normalize8()



//@@
//-----------------------------------------------------------------------------
// DIB_Mirror8()
// : 그림 위-아래 를 뒤집는다. 원래 메모리에 뒤집혀서 들어가기 때문에...
// ** 8비트 전용
//-----------------------------------------------------------------------------
int DIB_Mirror8( stDIB* pDib8 )
{
	int x=0, y=0;

	int imgW = (pDib8->m_pInfoHeader->biWidth) +3&~3;
	int imgH = (pDib8->m_pInfoHeader->biHeight);

	uchar* pOrg = pDib8->m_pBits;
	uchar* pBuf = (uchar *) gp_mem_func.malloc( 
		                           pDib8->m_pInfoHeader->biSizeImage );

	for( y=0; y<imgH; y++ )
	for( x=0; x<imgW; x++ )
	{
		pBuf[ imgW*y +x ] = pOrg[ imgW*(imgH-y-1) +x ];
	}


	// 에뮬레이터에서 오류, 기계에선 잘됨.
	//gp_str_func.memcpy( pOrg, pBuf, pDib8->m_pInfoHeader->biSizeImage );
	

	for( y=0; y<imgH; y++ )
	for( x=0; x<imgW; x++ )
	{
		pOrg[ imgW*y+x ] = pBuf[ imgW*y+x ];
	}
	


	gp_mem_func.free( pBuf );

	return TRUE;
}// end of DIB_Flip8()



//@@
//-----------------------------------------------------------------------------
// DIB_Rotate8()
// : 시계방향으로 90도 회전. 이유는 LCD가 원래 그렇게 되있기 때문에
// ** 8비트 전용
//-----------------------------------------------------------------------------
int DIB_Rotate8( stDIB* pDib8 )
{
	int x=0, y=0;

	int imgW = (pDib8->m_pInfoHeader->biWidth) +3&~3;
	int imgH = (pDib8->m_pInfoHeader->biHeight);

	uchar* pOrg = pDib8->m_pBits;
	uchar* pBuf = (uchar *) gp_mem_func.malloc( 
		                           pDib8->m_pInfoHeader->biSizeImage );

	for( y=0; y<imgH; y++ )
	for( x=0; x<imgW; x++ )
	{
		//pBuf[ imgH*x +(imgH-1-y) ] = pOrg[ imgW*y +x ];

		pBuf[ imgH*x +(imgH-1-y) ] = pOrg[ imgW*y +x ];
	}


	// 에뮬레이터에서 오류, 기계에선 잘됨.
	//gp_str_func.memcpy( pOrg, pBuf, pDib8->m_pInfoHeader->biSizeImage );
	

	for( y=0; y<imgH; y++ )
	for( x=0; x<imgW; x++ )
	{
		pOrg[ imgW*y+x ] = pBuf[ imgW*y+x ];

	}
	


	gp_mem_func.free( pBuf );

	return TRUE;
}// end of DIB_Rotate8()




