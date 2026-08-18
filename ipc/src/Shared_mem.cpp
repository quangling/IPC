#include "Shared_mem.h" 
#include <stdio.h> 
#include <sys/mman.h> 
#include <sys/stat.h> 
#include <fcntl.h> 
#include <unistd.h> 
#include <sys/types.h> 
#include <errno.h> 

#define NAME_MAX 255 
Shared_mem::Shared_mem() 
{ 
    Address = D_NULL; 
} 

Shared_mem::~Shared_mem() 
{ 

} 

E_ERROR_CODE Shared_mem::open(const UI_8* name, B_8 create, E_ACCESS_MODE access_mode, UI_32 size, void** addr) 
{ 
    E_ERROR_CODE error_code = E_SUCCESS; 
    size_t len; 
    int oflag = 0; 
    int fd = -1; 
    int ret; 
    struct stat buf; 
    void* ad; 
    int prot = 0; 
    if (name == D_NULL || addr == D_NULL) { 
        printf("invalid param. name=%p, addr=%p\n", (const void*)name, (void*)addr); 
        error_code = E_INVALID_PARAM; 
    } 
    else 
    { 
        len = strlen((const char*)name); 
        if (len > NAME_MAX) 
        { 
            printf("invalid param. name length (%zu) is too long\n", len); 
            error_code = E_INVALID_PARAM; 
        } 
        else 
        { 
            (void)strncpy((char*)Name, (const char*)name, len+1); 
        } 
    } 
    if (error_code == E_SUCCESS && create == D_TRUE && size == 0) 
    { 
        printf("invalid param. size=%u\n", size); 
        error_code = E_INVALID_PARAM; 
    } 
    if (error_code == E_SUCCESS) 
    { 
        if (access_mode == E_WRONLY) { 
            oflag = O_WRONLY; 
            prot = PROT_WRITE; 
        } 
        else if (access_mode == E_RDWR) 
        { 
            oflag = O_RDWR; 
            prot = PROT_READ | PROT_WRITE; 
        } 
        else if (access_mode == E_RDONLY) 
        { 
            oflag = O_RDONLY; 
            prot = PROT_READ; 
        } 

        if (create == D_TRUE) 
        { 
            oflag |= O_CREAT; 
        } 

        fd = shm_open((const char*)name, oflag, S_IRWXU | S_IRWXG | S_IRWXO); 
        if (fd == -1) 
        { 
            if ((errno == ENOENT) && (create == D_FALSE)) 
            { 
                printf("shm_open: try later. errno=%d,name=%s,oflag=%d\n", errno,name,oflag); 
            } 
            else 
            { 
                printf("shm_open error. errno=%d,name=%s,oflag=%d\n", errno,name,oflag); 
            } 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            /* get file status so we can check size */ 
            ret = fstat(fd, &buf); 
            if (ret == -1) 
            { 
                printf("fstat error. errno=%d,name=%s\n", errno, name); 
                error_code = E_FAILURE; 
            } 
        } 
    } 

    if (error_code == E_SUCCESS && create == D_TRUE) 
    { 
        if (buf.st_size == 0) 
        { 
            ret = ftruncate(fd,size); 
            if (ret == -1) 
            { 
                printf("ftruncate error. errno=%d size=%u name=%s\n", errno,(unsigned int)size, name); 
                error_code = E_FAILURE; 
            } 
        } 
        else 
        { 
            if (buf.st_size < size) 
            { 
                printf("File size is small. size=%u,buf.st_size=%lld name=%s\n",(unsigned int)size,(long long)buf.st_size, name); 
                error_code = E_FAILURE; 
            } 
        } 
    } 

    if (error_code == E_SUCCESS) 
    { 
        ad = mmap(NULL,size,prot,MAP_SHARED,fd,0); 
        if (ad == MAP_FAILED) 
        { 
            printf("mmap error. errno=%d size=%u,prot=%d,name=%s\n", errno,(unsigned int)size,prot,name); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            *addr = ad; 
            Address = *addr; 
            Size = size; 
        } 
    } 

    if (fd != -1) 
    { 
        ret = close(fd); 
        if (ret == -1) 
        { 
            printf("close error. errno=%d,name=%s\n", errno,name); 
            error_code = E_FAILURE; 
        } 
    } 

    return error_code; 
} 

E_ERROR_CODE Shared_mem::unmap() 
{ 

    int return_value; 
    E_ERROR_CODE error_code = E_SUCCESS; 
    if (Address == D_NULL) 
    { 
        printf("Address is NULL.\n"); 
        error_code = E_INVALID_PARAM; 
    } 

    if (error_code == E_SUCCESS) 
    { 
        return_value = munmap(Address,Size); 
        if (return_value == -1) 
        { 
            printf("munmap error. errno=%d adr=%p,Size=%u,Name=%s\n", errno,Address,(unsigned int)Size,Name); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            Address = D_NULL; 
            Size = 0; 
        } 
    } 
    return error_code; 
} 

E_ERROR_CODE Shared_mem::unlink() 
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
        return_value = shm_unlink((const char*)Name); 
        if (return_value == -1) 
        { 
            printf("shm_unlink error. errno=%d Name=%s\n", errno,Name); 
            error_code = E_FAILURE; 
        } 
        else 
        { 
            Name[0] = (UI_8)NULL; 
        } 
    } 

    return error_code; 
}
