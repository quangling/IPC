#include "IPC_cif.h" 
#include "Message_queue.h" 
#include "Shared_mem.h"
#include "Smpr.h"
#include "IPC_conf.h" 
#include "stdio.h" 

enum E_INST_STATE{ 
 E_NOT_USE, 
 E_USE 
}; 

/* Common */ 
static E_ERROR_CODE get_inst_index(E_INST_STATE *state, const UI_32 inst_num, UI_32* index){ 
    UI_32 i; 
    E_ERROR_CODE ret = E_NO_RESOURCE; 

    if ((state != NULL) && (index != NULL)) { 
        for(i = 0; i < inst_num; i++){ 
            if (state[i] == E_NOT_USE){ 
                state[i] = E_USE; 
                *index = i; 
                ret = E_SUCCESS; 
                break; 
            } 
        } 
    } else { 
        ret = E_INVALID_PARAM; 
    } 
    return ret; 
} 

/* Message queue */ 
static E_INST_STATE Msg_state[Msg_inst_num] = {}; 
static Message_queue Msg_inst[Msg_inst_num]; 

E_ERROR_CODE message_close(UI_32 index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Msg_inst_num) { 
        printf("invalid index. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Msg_inst[index].close(); 
    } 
    return ret; 
} 

E_ERROR_CODE message_open(const UI_8* name, B_8 create, B_8 wait, UI_32 msg_num, UI_32 msg_size, UI_32* index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    UI_32 i; 
    if (index == NULL) { 
        printf("invalid param. (index is null)\n"); 
        ret = E_INVALID_PARAM; 
    } 

    if (ret == E_SUCCESS) { 
        ret = get_inst_index(Msg_state, Msg_inst_num, &i); 
        if (ret != E_SUCCESS) { 
            printf("get_inst_index error. ret=%d\n", ret); 
        } 
    } 

    if (ret == E_SUCCESS) { 
        ret = Msg_inst[i].open(name, create, wait, msg_num, msg_size); 
        if (ret == E_SUCCESS) { 
            *index = i; 
        } else { 
            /* release instance resource */ 
            (void)message_deinit(i); 
        } 
    } 
    return ret; 
} 

E_ERROR_CODE message_receive(UI_8* msg, UI_32 size, UI_32 index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Msg_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Msg_inst[index].receive(msg, size); 
    } 
    return ret; 
} 

E_ERROR_CODE message_send(const UI_8* msg, UI_32 size, UI_32 priority, UI_32 index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Msg_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Msg_inst[index].send(msg, size, priority); 
    } 
    return ret; 
} 

E_ERROR_CODE message_unlink(UI_32 index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Msg_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        Msg_inst[index].unlink(); 
    } 
    return ret; 
} 

E_ERROR_CODE message_deinit(UI_32 index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Msg_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        Msg_state[index] = E_NOT_USE; 
    } 
    return ret; 
} 

/* Shared memory */ 
static E_INST_STATE Mem_state[Mem_inst_num] = {}; 
static Shared_mem Mem_inst[Mem_inst_num]; 

E_ERROR_CODE shared_mem_unmap(UI_32 index) { 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Mem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Mem_inst[index].unmap(); 
    } 
    return ret; 
} 

E_ERROR_CODE shared_mem_open(const UI_8* name, B_8 create, E_ACCESS_MODE access_mode, UI_32 size, void** addr, UI_32* index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    UI_32 i; 

    if (index == NULL) 
    { 
        printf("invalid param. (index is null)\n"); 
        ret = E_INVALID_PARAM; 
    } 

    if (ret == E_SUCCESS) { 
        ret = get_inst_index(Mem_state, Mem_inst_num, &i); 
        if (ret != E_SUCCESS) { 
            printf("get_inst_index error. ret=%d\n", ret); 
        } 
    } 
    if (ret == E_SUCCESS) { 
        ret = Mem_inst[i].open(name, create, access_mode, size, addr); 
        if (ret == E_SUCCESS) { 
            *index = i; 
        } else { 
            /* release instance resource */ 
            (void)shared_mem_deinit(i); 
        } 
    } 
    return ret; 
} 

E_ERROR_CODE shared_mem_unlink(UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Mem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Mem_inst[index].unlink(); 
    } 
    return ret; 
} 

E_ERROR_CODE shared_mem_deinit(UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Mem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        Mem_state[index] = E_NOT_USE; 
    } 
    return ret; 
} 

/* Semaphore */ 
static E_INST_STATE Sem_state[Sem_inst_num] = {}; 
static Smpr Sem_inst[Sem_inst_num]; 

E_ERROR_CODE semaphore_close(UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Sem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Sem_inst[index].close(); 
    } 
    return ret; 
} 

E_ERROR_CODE semaphore_lock(E_WAIT_TYPE wait, UI_32 usec, UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Sem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Sem_inst[index].lock(wait, usec); 
    } 
    return ret; 
} 

E_ERROR_CODE semaphore_open(const UI_8* name, B_8 create, UI_32 resource_num, UI_32* index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    UI_32 i; 

    if (index == NULL) { 
        printf("index pointer is null.\n"); 
        ret = E_INVALID_PARAM; 
    } 

    if (ret == E_SUCCESS) { 
        ret = get_inst_index(Sem_state, Sem_inst_num, &i); 
        if (ret != E_SUCCESS) { 
            printf("get_inst_index error. ret=%d\n", ret); 
        } 
    } 

    if (ret == E_SUCCESS) { 
        ret = Sem_inst[i].open(name, create, resource_num); 
        if (ret == E_SUCCESS) { 
            *index = i; 
        } else { 
            /* release instance resource */ 
            (void)semaphore_deinit(i); 
        } 
    } 
    return ret; 
} 

E_ERROR_CODE semaphore_unlink(UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Sem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Sem_inst[index].unlink(); 
    } 
    return ret; 
} 

E_ERROR_CODE semaphore_unlock(UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Sem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Sem_inst[index].unlock(); 
    } 
    return ret; 
} 

E_ERROR_CODE semaphore_deinit(UI_32 index){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Sem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        Sem_state[index] = E_NOT_USE; 
    } 
    return ret; 
} 

E_ERROR_CODE semaphore_getvalue(UI_32 index, SI_32* sval){ 
    E_ERROR_CODE ret = E_SUCCESS; 
    if (index >= Sem_inst_num) { 
        printf("invalid param. index=%d\n", index); 
        ret = E_INVALID_PARAM; 
    } 
    if (ret == E_SUCCESS) { 
        ret = Sem_inst[index].getvalue(sval); 
    } 
    return ret; 
}
