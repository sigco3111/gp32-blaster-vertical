/******************************************************************************
 gpInput.h :
 GP32 Input Interface *Header*

 =============================================================================

 * Update: 
   - 
                                                            by klayman@gs
******************************************************************************/

/*
입력값은 32bits Data로 처리된다. / 실제표현은 10bits만 사용된다.

1 2 3 4 5 6 7 8 9 0
-------------------
| | | | | | | | | |   
| | | | | | | | | +-- GPC_VK_LEFT	0x0001
| | | | | | | | +---- GPC_VK_DOWN	0x0002
| | | | | | | +------ GPC_VK_RIGHT	0x0004
| | | | | | +-------- GPC_VK_UP		0x0008
| | | | | | 
| | | | | +---------- GPC_VK_FL		0x0010
| | | | +------------ GPC_VK_FB		0x0020
| | | +-------------- GPC_VK_FA		0x0040
| | +---------------- GPC_VK_FR		0x0080
| |
| +------------------ GPC_VK_START	0x0100
+-------------------- GPC_VK_SELECT	0x0200

					  GPC_VK_NONE	0x0000
*/


#ifndef __GP_INPUT_H__
#define __GP_INPUT_H__



//@@
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <math.h>

#include "gpdef.h"
#include "gpstdio.h"
#include "gpstdlib.h"
#include "gpgraphic.h"
#include "gpfont.h"
//#include "gpmm.h"
//#include "gpcomm.h"
//#include "gpnetlib.h"



//@@
//-----------------------------------------------------------------------------

//// 버튼 입력값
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

//// 버튼 상태
#define GIK_STATE_UP      0	 // 안누름
#define GIK_STATE_DOWN    1  // 누름
#define GIK_STATE_HOLD    2  // 이미 눌렀음



//@@
//-----------------------------------------------------------------------------
typedef struct {
	
	int m_nInputCur;
	int m_nInputOld;

} stGPINPUT;


//@@
//-----------------------------------------------------------------------------
void GI_InitMember		( stGPINPUT* pGI );

void GI_Init			( stGPINPUT* pGI );
void GI_Shutdown		( stGPINPUT* pGI );

void GI_UpdateState		( stGPINPUT* pGI );
int  GI_KeyDown			( stGPINPUT* pGI, int nKey );

void GI_UpdateStateEx	( stGPINPUT* pGI );
int  GI_KeyDownEx		( stGPINPUT* pGI, int nKey );

int  GI_KeyChanged		( stGPINPUT* pGI );

#endif//__GP_INPUT_H__

