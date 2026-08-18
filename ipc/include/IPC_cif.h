#pragma once

#include "Common.h" 

#ifdef __cplusplus 
extern "C" { 
#endif /* __cplusplus */ 
/* Message queue */ 
extern E_ERROR_CODE message_close(UI_32 index); 
extern E_ERROR_CODE message_open(const UI_8* name, B_8 create, B_8 wait, UI_32 msg_num, UI_32 msg_size, UI_32* index); 
extern E_ERROR_CODE message_receive(UI_8* msg, UI_32 size, UI_32 index); 
extern E_ERROR_CODE message_send(const UI_8* msg, UI_32 size, UI_32 priority, UI_32 index); 
extern E_ERROR_CODE message_unlink(UI_32 index); 
extern E_ERROR_CODE message_deinit(UI_32 index); 

/* Shared memory */ 
extern E_ERROR_CODE shared_mem_unmap(UI_32 index); 
extern E_ERROR_CODE shared_mem_open(const UI_8* name, B_8 create, E_ACCESS_MODE access_mode, UI_32 size, void** addr, UI_32* index); 
extern E_ERROR_CODE shared_mem_unlink(UI_32 index); 
extern E_ERROR_CODE shared_mem_deinit(UI_32 index); 

/* Semaphore */ 
extern E_ERROR_CODE semaphore_close(UI_32 index); 
extern E_ERROR_CODE semaphore_lock(E_WAIT_TYPE wait, UI_32 usec, UI_32 index); 
extern E_ERROR_CODE semaphore_open(const UI_8* name, B_8 create, UI_32 resource_num, UI_32* index); 
extern E_ERROR_CODE semaphore_unlink(UI_32 index); 
extern E_ERROR_CODE semaphore_unlock(UI_32 index); 
extern E_ERROR_CODE semaphore_deinit(UI_32 index); 
extern E_ERROR_CODE semaphore_getvalue(UI_32 index, SI_32* sval); 

#ifdef __cplusplus 
} 
#endif /* __cplusplus */
