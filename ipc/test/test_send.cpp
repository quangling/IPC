#include "IPC_cif.h"
#include <cstring> 
#include <cstdio> 

int main(int argc, char** argv) 
{ 
    const char* name = (argc > 1) ? argv[1] : "/test_queue"; 
    UI_32 index = 0; 
    E_ERROR_CODE ret = message_open((const UI_8*)name, D_TRUE, D_TRUE, 10, 8192, &index); 
    if (ret != E_SUCCESS) { 
        printf("message_open failed. ret=%d\n", ret); 
        return 1; 
    } 

    const char* msg = "hello from sender"; 
    ret = message_send((const UI_8*)msg, (UI_32)(strlen(msg) + 1), 1, index); 
    if (ret != E_SUCCESS) { 
        printf("message_send failed. ret=%d\n", ret); 
        (void)message_close(index); 
        return 1; 
    } 

    printf("sent: %s\n", msg); 
    (void)message_close(index); 
    return 0; 
} 
