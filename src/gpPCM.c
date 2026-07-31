
#include "gpPCM.h"


//@@
//-----------------------------------------------------------------------------
void GPCM_Init( PCM_SR sr, PCM_BIT bit )
{
	GpPcmInit( sr, bit );

}// end of GPCM_Init()

//@@
//-----------------------------------------------------------------------------
void GPCM_Shutdown()
{
	GPCM_StopAll();

}// end of GPCM_Shutdown()


//@@
//-----------------------------------------------------------------------------
void GPCM_InitMember( stGPPCM* pGPCM )
{
	if( pGPCM->m_pSefData != NULL )
	{
		gp_mem_func.free( pGPCM->m_pSefData );
		pGPCM->m_pSefData = NULL;

		pGPCM->m_nSize = 0;
	}

}// end of GPCM_InitMember()


//@@
//-----------------------------------------------------------------------------
int GPCM_LoadSef( stGPPCM* pGPCM, const char* szSefFile )
{
	ERR_CODE			err_code;
	F_HANDLE			hFile	   = 0;
	ulong				nReadCount = 0;

	ulong				nSefTag;			//4
	ulong				nSefSize;			//4
	
	//// Open File
	err_code = GpFileOpen( szSefFile, OPEN_R, &hFile );
	if( err_code != SM_OK )
	{
		//QuitBox( "DIB_Load(): 파일 열기 실패" );
		return FALSE;
	}

	//// nSefTag
	GpFileRead( hFile, &nSefTag, 4, &nReadCount );
	if( nSefTag != 0x20666573 ) // <-- "sef "
	{
		//잘못된 파일 
		return FALSE;
	}

	//// nSefSize
	GpFileRead( hFile, &nSefSize, 4, &nReadCount );


	pGPCM->m_nSize = nSefSize;
	pGPCM->m_pSefData = (ushort *) gp_mem_func.malloc( pGPCM->m_nSize );

	GpFileRead( hFile, pGPCM->m_pSefData, pGPCM->m_nSize, &nReadCount );
	
	//// File Close
	GpFileClose( hFile );

	return TRUE;
}// end of GPCM_LoadSef()


//@@
//-----------------------------------------------------------------------------
int GPCM_LoadRaw( stGPPCM* pGPCM, ushort* pSefDataIn, int nSize )
{
	if( pGPCM == NULL ) return FALSE;

	pGPCM->m_pSefData	= pSefDataIn;
	pGPCM->m_nSize		= nSize;

	return TRUE;
}// end of GPCM_LoadRaw()


//@@
//-----------------------------------------------------------------------------
void GPCM_Delete( stGPPCM* pGPCM )
{
	if( pGPCM->m_pSefData != NULL )
	{
		gp_mem_func.free( pGPCM->m_pSefData );
		pGPCM->m_pSefData = NULL;

		pGPCM->m_nSize = 0;
	}

}// end of GPCM_Delete()


//@@
//-----------------------------------------------------------------------------
int GPCM_Play( stGPPCM* pGPCM, int bLoop )
{
	if( pGPCM->m_pSefData == NULL ) return FALSE;

	return GpPcmPlay( pGPCM->m_pSefData, pGPCM->m_nSize, bLoop ) ;

}// end of GPCM_Play()


//@@
//-----------------------------------------------------------------------------
void GPCM_PlayOnly( stGPPCM* pGPCM )
{
	GpPcmOnlyKill( pGPCM->m_pSefData );

}// end of GPCM_PlayOnly()


//@@
//-----------------------------------------------------------------------------
void GPCM_Stop( stGPPCM* pGPCM )
{
	GpPcmRemove( pGPCM->m_pSefData );
}// end of GPCM_Stop()


//@@
//-----------------------------------------------------------------------------
void GPCM_StopAll()
{
	GpPcmStop();

}// end of GPCM_StopAll()


