/********************************************************************
  gpOSD.c
  ===========================================================================
  GP32 On-Screen0Display / C Source

********************************************************************/


#include "gpOSD.h"


//@@
//-------------------------------------------------------------------
void  GOSD_Create		( stGPOSD* pGO, stGPINPUT* pGIRef,
						  int bStartOn  )
{
#ifdef _USE_OSD
	
	GST_Start( &pGO->m_gstFPS, 1000 );

	GDS_Create8( &pGO->m_gdsPanel, OSD_W, OSD_H );

	pGO->m_bShow = bStartOn;

	pGO->m_pGIRef = pGIRef;

#endif//_USE_OSD
}// end of GOSD_Create()

				
//@@
//-------------------------------------------------------------------
void  GOSD_Shutdown		( stGPOSD* pGO )
{
#ifdef _USE_OSD

	GDS_Delete8( &pGO->m_gdsPanel );

#endif//_USE_OSD
}// end of GOSD_Shutdown()

		
//@@
//-------------------------------------------------------------------
void  GOSD_Show( stGPOSD* pGO, GPDRAWSURFACE* pGDS )
{
#ifdef _USE_OSD

	static char szFPS[20];


	// Start + Select + L --> OSD 보이기
	// Start + Select + R --> OSD 숨기기
	if( GI_KeyDownEx( pGO->m_pGIRef,  GIK_START )
		&& GI_KeyDownEx( pGO->m_pGIRef,  GIK_SELECT ) )
	{
		if( GI_KeyDownEx( pGO->m_pGIRef,  GIK_R ) )
			pGO->m_bShow = FALSE;
		else
		if( GI_KeyDownEx( pGO->m_pGIRef,  GIK_L ) )
			pGO->m_bShow = TRUE;
	}



	if( pGO->m_bShow == FALSE ) return;

	// 패널 한번 밀고
//	GpRectFill( NULL, &pGO->m_gdsPanel, 0,0,OSD_W,OSD_H, OSD_COLOR1 );
	GDS_FillColor8( &pGO->m_gdsPanel, 0,0,OSD_W,OSD_H, OSD_COLOR1 );

	// 시간계산하고
	if( GST_IsAlarmTime( &pGO->m_gstFPS ) )
	{
		gp_str_func.sprintf( szFPS, "FPS : %3d", 
			                 GST_GetCount(&pGO->m_gstFPS) );

		GST_Restart( &pGO->m_gstFPS );

	}//m_gstFPS

	// 글자 한번 찍고
	GpTextOut( NULL, &pGO->m_gdsPanel, 2, 1, szFPS, OSD_TEXT_COLOR2 );		
	
	// 패널전체를 화면에 찍고
	GDS_Blt8( NULL, 
			  &pGO->m_gdsPanel, 
			  0,0, 
		      pGDS, 
			  320-OSD_W, 0, 
			  0,0 );

#endif//_USE_OSD	
}// end of GOSD_Show()


