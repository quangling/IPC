#include "IPC_cif.h"
#include <cstdio> 
#include <cstring> 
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
    const char* msg = "Hello from shared mem sender"; 
    const UI_32 payload_size = 1024; 
    const UI_32 total_size = sizeof(ShmHeader) + payload_size; 

    E_ERROR_CODE ret = shared_mem_open((const UI_8*)name, D_TRUE, E_RDWR, total_size, &addr, &index); 
    if (ret != E_SUCCESS) { 
        printf("shared_mem_open failed. ret=%d\n", ret); 
        return 1; 
    } 

    ShmHeader* hdr = (ShmHeader*)addr; 
    hdr->ready = 0; 
    hdr->size = 0; 

    char* payload = (char*)addr + sizeof(ShmHeader); 
    strncpy(payload, msg, payload_size - 1); 
    payload[payload_size - 1] = '\0'; 

    hdr->size = (UI_32)(strlen(payload) + 1); 
    /* publish */ 
    hdr->ready = 1; 

    printf("sender: wrote %u bytes: %s\n", hdr->size, payload); 

    /* wait a bit so receiver can read before we cleanup */ 
    sleep(5); 

    (void)shared_mem_unmap(index); 
    (void)shared_mem_unlink(index); 
    (void)shared_mem_deinit(index); 
    return 0; 
} 
