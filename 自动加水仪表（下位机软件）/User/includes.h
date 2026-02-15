/* ----------------------------------------------------------
	C语言主要的包含文件 
 * ---------------------------------------------------------- */
#ifndef __INCLUDES_H__
#define __INCLUDES_H__
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdarg.h>
#include <stm32f10x.h>	    

#ifndef tag_BOOL
#define tag_BOOL
typedef unsigned char   BOOL;
#endif

#ifndef tag_BYTE
#define tag_BYTE
typedef unsigned char BYTE;
#endif

#ifndef tag_WORD
#define tag_WORD
typedef unsigned short WORD;
#endif

#ifndef tag_DWORD
#define tag_DWORD
#ifndef DWORD
typedef unsigned long DWORD;    
#endif
#endif

#define BIGENDIAN

#ifdef BIGENDIAN
typedef union {
  WORD w;
  struct {
    BYTE hi;
    BYTE lo;
  }b;
} UDBYTE;

typedef union{
	DWORD w;
	struct {
		BYTE B4;
		BYTE B3;
		BYTE B2;
		BYTE B1;
	}b;		
}UDWORD; 

#else

typedef union {
  WORD w;
  struct {
    BYTE lo;
    BYTE hi;
  }b;
} UDBYTE;
typedef union{
	DWORD w;
	struct {
		BYTE B1;
		BYTE B2;
		BYTE B3;
		BYTE B4;
	}b;		
}UDWORD;

#endif
 
typedef unsigned char  uint8;
typedef unsigned short uint16;
typedef unsigned long  uint32;
typedef signed char    int8;
typedef signed short   int16;
typedef signed long    int32;

typedef unsigned char uchar;
typedef unsigned short uint;

typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;

#define UNIT8   uint8
#define UNIT16  uint16
#define UINT8   uint8
#define UINT16  uint16

#endif































