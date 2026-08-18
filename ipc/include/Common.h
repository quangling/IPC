#pragma once

#ifdef __cplusplus 
extern "C" { 
#endif 

typedef signed char SI_8; 
typedef unsigned char UI_8; 

typedef signed short SI_16; 
typedef unsigned short UI_16; 

typedef signed int SI_32; 
typedef unsigned int UI_32; 

typedef signed long SI_64; 
typedef unsigned long UI_64; 

typedef unsigned char B_8; 

typedef enum 
{ 
    E_RDONLY, 
    E_WRONLY, 
    E_RDWR 
} E_ACCESS_MODE; 

typedef enum 
{ 
    E_SUCCESS, 
    E_FAILURE, 
    E_INVALID_PARAM, 
    E_MESSAGE_FULL, 
    E_MESSAGE_EMPTY, 
    E_BUFFER_EMPTY, 
    E_DATA_MISSING, 
    E_BUFFER_FULL, 
    E_NO_RESOURCE, 
    E_TIMEOUT, 
    E_NOT_SUPPORT 
} E_ERROR_CODE; 

typedef enum 
{ 
    E_NO_WAIT, 
    E_TIMED_WAIT, 
    E_WAIT 
} E_WAIT_TYPE; 

#define D_OK    ((SI_8)0)  /* OK */
#define D_NG    ((SI_8)-1) /* NG */

#define D_TRUE  ((B_8)1) /* True */
#define D_FALSE	((B_8)0)	/* False	*/
#define D_ON	((UI_8)1)	/* ON	*/
#define D_OFF	((UI_8)0)	/* OFF	*/

#define D_NON_EDGE  ((UI_8)0) /* No change edge */
#define D_ON_EDGE   ((UI_8)1) /* OFF -> ON change edge */
#define D_OFF_EDGE  ((UI_8)2) /* ON -> OFF change edge */

#define D_HIGH	((UI_8)1)	/* High level	*/
#define D_LOW	((UI_8)0)	/* Low level	*/

#define D_ENABLE	((UI_8)1)	/* ENABLE	*/
#define D_DISABLE	((UI_8)0)	/* DISABLE	*/

#define D_NULL	0	/* NULL	*/

#ifdef __cplusplus 
} 
#endif 
