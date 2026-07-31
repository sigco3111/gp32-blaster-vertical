

#include "gpInput.h"



//@@
//-----------------------------------------------------------------------------
void GI_Init( stGPINPUT* pGI )
{
	GpKeyInit();

}// end of GI_Init()


//@@
//-----------------------------------------------------------------------------
void GI_Shutdown( stGPINPUT* pGI )
{
	memset( pGI, 0, sizeof(stGPINPUT) );
	
}// end of GI_Shutdown()


//@@
//-----------------------------------------------------------------------------
void GI_InitMember( stGPINPUT* pGI )
{
	memset( pGI, 0, sizeof(stGPINPUT) );
}// end of GI_InitMember()


//@@
//-----------------------------------------------------------------------------
void GI_UpdateState( stGPINPUT* pGI )
{
	//pGI->m_nInputOld = pGI->m_nInputCur;
	pGI->m_nInputCur = GpKeyGet();

}// end of GI_UpdateState()


void GI_UpdateStateEx( stGPINPUT* pGI )
{
	pGI->m_nInputOld = pGI->m_nInputCur;
	GpKeyGetEx( &pGI->m_nInputCur );
	
}// end of GI_UpdateState()


/* --> gpInput.h or gpdef.h (SDK)
#define GIK_NONE	0x0000
#define GIK_LEFT	0x0001
#define GIK_DOWN	0x0002
#define GIK_RIGHT	0x0004
#define GIK_UP		0x0008
#define GIK_L		0x0010
#define GIK_B		0x0020
#define GIK_A		0x0040
#define GIK_R		0x0080
#define GIK_START	0x0100
#define GIK_SELECT	0x0200
*/
//@@
//-----------------------------------------------------------------------------
int  GI_KeyDown( stGPINPUT* pGI, int nKey )
{
	if( pGI->m_nInputCur == nKey )
		return GIK_STATE_DOWN;
	else
		return GIK_STATE_UP;
	
}// end of GI_KeyDown()


int  GI_KeyDownEx( stGPINPUT* pGI, int nKey )
{
	if( pGI->m_nInputCur & nKey )
	{
		if( pGI->m_nInputOld & nKey )
			return GIK_STATE_HOLD;
		else
			return GIK_STATE_DOWN;
	}
	else
		return GIK_STATE_UP;
	
}// end of GI_KeyDownEx()


int  GI_KeyChanged( stGPINPUT* pGI )
{
	if( pGI->m_nInputCur ^ pGI->m_nInputOld )
	{
		return FALSE;
	}
	else
		return TRUE;
	
}// end of GI_KeyChanged()


