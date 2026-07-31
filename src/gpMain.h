
#ifndef	__GPMAIN_H__
#define	__GPMAIN_H__


//@@Includes
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "gpdef.h"
#include "gpstdlib.h"
#include "gpstdio.h"
#include "gpgraphic.h"
#include "gpfont.h"
#include "gpmm.h"
#include "gpcomm.h"
#include "gpnetlib.h"





//@@Defines
//-----------------------------------------------------------------------------
//typedef UCHAR unsigned char

#define LCD_BPP 8



//@@Func ProtoType
//-----------------------------------------------------------------------------
void	GpMain			(void * arg);

void	System_Init		(void);
void	System_Main		(void);
void	System_Shutdown	(void);


void	NowLoading		(void);
void	GameOver_Init	(void);
int		GameOver_Loop	(void);


#endif//__GPMAIN_H__
