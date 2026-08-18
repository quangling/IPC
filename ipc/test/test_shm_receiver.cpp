#include "IPC_cif.h"
#include <cstdio> 
#include <cstdlib> 
#include <unistd.h> 

struct ShmHeader { 
    UI_32 ready; /* 0 = not ready, 1 = ready */ 
    UI_32 size; /* payload size */ 
}; 

int main(int argc, char** argv) 
{ 
    const char* name = (argc > 1) ? argv[1] : "/test_shm"; 
    UI_32 index = 0; 
    void* addr = NULL; 
    const UI_32 payload_size = 1024; 
    const UI_32 total_size = sizeof(ShmHeader) + payload_size; 

    E_ERROR_CODE ret = shared_mem_open((const UI_8*)name, D_FALSE, E_RDONLY, total_size, &addr, &index); 
    if (ret != E_SUCCESS) { 
        printf("shared_mem_open failed. ret=%d\n", ret); 
        return 1; 
    } 

    ShmHeader* hdr = (ShmHeader*)addr; 
    char* payload = (char*)addr + sizeof(ShmHeader); 

    /* wait until sender sets ready */ 
    int wait_ms = 0; 
    while (hdr->ready == 0 && wait_ms < 10000) { 
        usleep(100 * 1000); /* 100ms */ 
        wait_ms += 100; 
    } 

    if (hdr->ready == 0) { 
        printf("timeout waiting for data\n"); 
        (void)shared_mem_unmap(index); 
        (void)shared_mem_deinit(index); 
        return 1; 
    } 

    printf("receiver: got %u bytes: %s\n", hdr->size, payload); 

    (void)shared_mem_unmap(index); 
    (void)shared_mem_deinit(index); 
    return 0; 
} 
