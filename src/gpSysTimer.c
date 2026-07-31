/********************************************************************
  gpSysTimer.c
  ===========================================================================
  GP32 시스템 타이머 / C Source

********************************************************************/


#include "gpSysTimer.h"


//@@
//-------------------------------------------------------------------
void GST_Start ( stGPSYSTIMER* pT, unsigned int tLimit )
{
	pT->m_nCount	 = 0;
	pT->m_nCurCount  = 0;
	pT->m_tLimit	 = tLimit;
	pT->m_tStart	 = GpTickCountGet(); 

}// end of GST_Start()


//@@
//-------------------------------------------------------------------
void GST_Restart ( stGPSYSTIMER* pT )
{ 
	pT->m_nCurCount  = 0;
	pT->m_tStart	 = GpTickCountGet(); 

}// end of GST_Restart()


//@@
//-------------------------------------------------------------------
int GST_IsAlarmTime( stGPSYSTIMER* pT )
{
	if( GpTickCountGet() - pT->m_tStart > pT->m_tLimit )
	{
		GST_Restart( pT );
		return TRUE;
	}
	else 
	{
		pT->m_nCount = ++pT->m_nCurCount;
		return FALSE;
	}

}// end of GST_IsAlarmTime()

