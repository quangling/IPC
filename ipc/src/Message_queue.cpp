#include "Message_queue.h" 
#include <cstdio> 
#include <fcntl.h> 
#include <sys/stat.h> 
#include <string.h> 
#include <cstdint> 

#define D_COUNT_MAX 100 
#define NAME_MAX 255 

Message_queue::Message_queue() 
{ 
    Descriptor = -1; PreErrno = 0; CallCounter = 0; 
} 

Message_queue::~Message_queue() 
{ 

} 

void Message_queue::incr_counter() 
{ 
    if (CallCounter > D_COUNT_MAX) 
    { 
        PreErrno = 0; 
        CallCounter = 0; 
    } 
    else 
    { 

    } 
    CallCounter++; 
} 

E_ERROR_CODE Message_queue::close() 
{ 
    int return_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Descriptor == -1) 
    { 
        printf("invalid Descriptor\n"); 
        error_code = E_INVALID_PARAM; 
    } 

    if (error_code == E_SUCCESS) 
    { 
        return_value = mq_close(Descriptor); 
        if (return_value == -1) { 
            printf("mq_close error. Name = %s\n", Name); 
            error_code = E_FAILURE; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Message_queue::open(const UI_8* name, B_8 create, B_8 wait, UI_32 msg_num, UI_32 msg_size) 
{ 
    E_ERROR_CODE error_code = E_SUCCESS; 
    size_t len = 0; 
    mq_attr attr = {}; 
    int oflag = O_RDWR; 
    if (name == NULL) { 
        printf("name is invalid\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    else { 
        len = strlen((const char*)name); 
    } 
    if (error_code == E_SUCCESS) 
    { 
        attr.mq_maxmsg = msg_num; 
        attr.mq_msgsize = msg_size; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        if (wait == D_FALSE) 
        { 
            oflag |= O_NONBLOCK; 
        } 
        if (create == D_TRUE) 
        { 
            Descriptor = mq_open((const char*)name, oflag | O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO,&attr); 
        } 
        else 
        { 
            Descriptor = mq_open((const char*)name,oflag); 
        } 
        if (Descriptor == -1) 
        { 
            printf("mq_open error. name=%s, create=%d, oflag=%d\n", name, create, oflag); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            (void)strncpy((char*)Name, (const char*)name, len+1); 
            Wait = wait; 
        } 
    } 

    return error_code; 
} 

E_ERROR_CODE Message_queue::receive(UI_8* msg, UI_32 size) 
{ 
    E_ERROR_CODE error_code = E_SUCCESS; 
    int return_value; 
    mq_attr attr = {}; 
    incr_counter(); 
    if (msg == NULL || size == 0) 
    { 
        printf("invalid param. msg=%p, size=%u\n", (void*)msg, (unsigned)size); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS && Descriptor == (mqd_t)-1) 
    { 
        printf("invalid Descriptor\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if ((error_code == E_SUCCESS) && (Wait == D_FALSE)) 
    { 
        return_value = mq_getattr(Descriptor, &attr); 
        if (return_value == 0) 
        { 
        if (attr.mq_curmsgs <= 0) 
        { 
            printf("Message queue is empty. %s\n", Name); 
            error_code = E_MESSAGE_EMPTY; 
        } 
        } 
        else 
        { 
            printf("mq_getattr error. Name=%s\n", Name); 
            error_code = E_FAILURE; 
        } 
    } 
    if (error_code == E_SUCCESS) 
    { 
        return_value = mq_receive(Descriptor,(char*)msg,size,NULL); 
        if (return_value == -1) 
        { 
            error_code = E_FAILURE; 
            printf("mq_receive error. Name=%s\n", Name); 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Message_queue::send(const UI_8* msg, UI_32 size, UI_32 priority) 
{ 
    E_ERROR_CODE error_code = E_SUCCESS; 
    int return_value; 
    mq_attr attr = {}; 
    incr_counter(); 
    if (msg == NULL || size == 0) 
    { 
        printf("invalid param. msg=%p, size=%u\n", (const void*)msg, (unsigned)size); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS && Descriptor == (mqd_t)-1) 
    { 
        printf("invalid Descriptor\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if ((error_code == E_SUCCESS) && (Wait == D_FALSE)) 
    { 
        return_value = mq_getattr(Descriptor,&attr); 
        if (return_value == 0) 
        { 
            if (attr.mq_curmsgs >= attr.mq_maxmsg) 
            { 
                printf("message queue is full. %s\n", Name); 
                error_code = E_MESSAGE_FULL; 
            } 
        } 
        else 
        { 
            printf("mq_getattr error. Name=%s\n", Name); 
            error_code = E_FAILURE; 
        } 
    } 
    if (error_code == E_SUCCESS) 
    { 
        return_value = mq_send(Descriptor,(const char*)msg,size,priority); 
        if (return_value == -1) 
        { 
            printf("mq_send error. Name=%s\n", Name); 
            error_code = E_FAILURE; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Message_queue::unlink() 
{ 

    int return_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Name[0] == (UI_8)NULL) 
    { 
        printf("invalid param. Name[0] is NULL\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        return_value = mq_unlink((const char*)Name); 
        if (return_value == -1) 
        { 
            printf("mq_unlink error. Name=%s\n", Name); 
            error_code = E_FAILURE; 
        } 
    } 
    return error_code; 
}