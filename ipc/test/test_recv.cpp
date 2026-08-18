#include "IPC_cif.h"
#include <cstdio> 
#include <cstdlib> 

int main(int argc, char** argv) 
{ 
    const char* name = (argc > 1) ? argv[1] : "/test_queue"; 
    UI_32 index = 0; 
    E_ERROR_CODE ret = message_open((const UI_8*)name, D_FALSE, D_TRUE, 10, 8192, &index); 
    if (ret != E_SUCCESS) { 
        printf("message_open failed. ret=%d\n", ret); 
        return 1; 
    } 

    static UI_8 buf[8192]; 
    ret = message_receive(buf, sizeof(buf), index); 
    if (ret != E_SUCCESS) { 
        printf("message_receive failed. ret=%d\n", ret); 
        (void)message_close(index); 
        return 1; 
    } 

    printf("received: %s\n", (char*)buf); 
    (void)message_close(index); 
    (void)message_unlink(index); 
    return 0; 
} 
