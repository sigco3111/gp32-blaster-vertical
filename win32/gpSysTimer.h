/******************************************************************************
  gpSysTimer.h
  ===========================================================================
  GP32 시스템 타이머 / Header


  [] Update	
    * 2002.10.04 - 최초 작업
                                                                by klayman@gs
******************************************************************************/


#ifndef __GP_SYS_TIMER_H__
#define __GP_SYS_TIMER_H__


//@@
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>

#include "gpdef.h"
#include "gpstdio.h"
#include "gpstdlib.h"



//@@
//=============================================================================
#define ONE_SECOND 1000



//@@
//=============================================================================
typedef struct 
{
	int				m_nCount;		// 제한시간동안 돌아간 횟수
	int				m_nCurCount;	// 시작서부터 현재까지의 횟수
	unsigned int	m_tStart;		// 시작시간
	unsigned int	m_tLimit;		// 제한시간 (알람시간?)

} stGPSYSTIMER;



//@@
//=============================================================================
#define GST_GetLimit(pT)		( (pT)->m_tLimit )
#define GST_SetLimit(pT,tLimit)	( (pT)->m_tLimit = tLimit )

#define GST_GetCurCount(pT)		( (pT)->m_nCurCount )
#define GST_SetCurCount(pT,num)	( (pT)->m_nCurCount = num )

#define GST_GetCount(pT)		( (pT)->m_nCount )
#define GST_SetCount(pT,num)	( (pT)->m_nCount = num )



//@@
//=============================================================================
void  GST_Start		 ( stGPSYSTIMER* pT, unsigned int tLimit );	
										// 이제부터 시작
void  GST_Restart	 ( stGPSYSTIMER* pT );				
										// 재시작
int	  GST_IsAlarmTime( stGPSYSTIMER* pT );			
										// '그 시간'이 되었는가?


#define TEST_TIMER_BEGIN(t)	{

#define TIMER_BEGIN(t)	if( GST_IsAlarmTime(&t) ) {
#define TIMER_END(t)	}




#endif//__GP_SYS_TIMER_H__
