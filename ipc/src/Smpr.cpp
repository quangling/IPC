#include "Smpr.h" 
#include <stdio.h> 
#include <fcntl.h> 
#include <sys/stat.h> 
#include <errno.h> 
#include <time.h> 
#include <limits.h>

Smpr::Smpr() 
{ 
    PreErrno = 0; CallCounter = 0; Sem = D_NULL; 
} 

Smpr::~Smpr() 
{ 

} 

void Smpr::incr_counter() 
{ 
    if (CallCounter > 100) 
    { 
        PreErrno = 0; 
        CallCounter = 0; 
    } 
    CallCounter++; 
} 

E_ERROR_CODE Smpr::close() 
{ 
    int return_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Sem == D_NULL) 
    { 
        printf("invalid param\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        return_value = sem_close(Sem); 
        if (return_value == -1) 
        { 
            printf("sem_close error. errno=%d Name=%s\n", errno, Name); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            Sem = NULL; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Smpr::getvalue(SI_32* sval) 
{ 
    int return_value; 
    int result_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Sem == D_NULL || sval == D_NULL) 
    { 
        printf("invalid param\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        return_value = sem_getvalue(Sem,&result_value); 
        if (return_value == -1) 
        { 
            printf("sem_getvalue error. errno=%d Name=%s\n", errno, Name); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            *sval = (SI_32)result_value; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Smpr::lock(E_WAIT_TYPE wait, UI_32 usec) 
{ 
    int ret; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    int checked_errno; 
    struct timespec times; 
    incr_counter(); 
    if (Sem == D_NULL) 
    { 
        printf("invalid param\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        errno = 0; 
        if (wait == E_NO_WAIT) 
        { 
            ret = sem_trywait(Sem); 
        } 
        else 
        { 
            if (wait == E_TIMED_WAIT) 
            { 
                ret = clock_gettime(CLOCK_REALTIME, &times); 
                if (ret == 0) 
                { 
                    times.tv_nsec += ((usec % 1000000) * 1000); 
                    times.tv_sec += ((usec / 1000000) + (times.tv_nsec / 1000000000)); 
                    times.tv_nsec %= 1000000000; 
                    ret = sem_timedwait(Sem,&times); 
                } 
            } 
            else 
            { 
                ret = sem_wait(Sem); 
            } 
        } 
        if (ret == -1) 
        { 
            checked_errno = errno; 
            if (checked_errno == EAGAIN) 
            { 
                error_code = E_NO_RESOURCE; 
                printf("sem_trywait: try again. errno=%d, wait=%d, Name=%s\n", checked_errno, wait, Name); 
            } 
            else 
            { 
                if (checked_errno == ETIMEDOUT || checked_errno == EINTR) 
                { 
                    error_code = E_TIMEOUT; 
                } 
                else 
                { 
                    error_code = E_FAILURE; 
                } 
                printf("sem_xxx error. errno=%d, wait=%d, Name=%s\n", checked_errno, wait, Name); 
            } 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Smpr::open(const UI_8* name, B_8 create, UI_32 resource_num) 
{ 
    sem_t* sem = NULL; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    size_t len = 0; 
    int oflag = 0; 
    if (name == D_NULL) 
    { 
        printf("name pointer is null.\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    else 
    { 
        len = strlen((const char*)name); 
    } 
    if (len < 2 || len > 256 || resource_num > SEM_VALUE_MAX) 
    { 
        printf("invalid param. name length=%zu, resource_num=%u\n", len, resource_num); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        if (create == D_TRUE) 
        { 
            oflag = O_CREAT; 
        } 
        sem = sem_open((const char*)name,oflag,S_IRWXU | S_IRWXG | S_IRWXO,resource_num); 
        if (sem == SEM_FAILED) 
        { 
            printf("sem_open error. errno=%d name=%s\n", errno, name); 
            error_code = E_FAILURE; 
            Sem = NULL; 
        } 
        else 
        { 
            (void)strncpy((char*)Name, (const char*)name, len+1); 
            Sem = sem; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Smpr::unlink() 
{ 
    int return_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Name[0] == (UI_8)NULL) 
    { 
        printf("Name[0] is NULL\n"); 
        error_code = E_INVALID_PARAM; 
    } 

    if (error_code == E_SUCCESS) 
    { 
        return_value = sem_unlink((const char*)Name); 
        if (return_value == -1) 
        { 
            printf("sem_unlink error. errno=%d Name=%s\n", errno, Name); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            Name[0] = (UI_8)NULL; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Smpr::unlock() 
{ 
    int return_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Sem == D_NULL) 
    { 
        printf("invalid param\n"); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        int retryCount = 0; 
        do 
        { 
            return_value = sem_post(Sem); 
        } while ((return_value == -1) && (errno == EINTR) && (++retryCount < 10)); 

        if (return_value == -1) 
        { 
            printf("sem_post error. errno=%d Name=%s\n", errno, Name); 
            error_code = E_FAILURE; 
        } 
    } 
    return error_code; 
}
