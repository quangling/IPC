extern "C"{ 
#pragma once

#include <mqueue.h> 
} 
#include "Common.h" 

class Message_queue 
{ 

public: 
    Message_queue(); 
    virtual ~Message_queue(); 

    E_ERROR_CODE close(); 
    E_ERROR_CODE open(const UI_8* name, B_8 create, B_8 wait, UI_32 msg_num = 10, UI_32 msg_size = 8192); 
    E_ERROR_CODE receive(UI_8* msg, UI_32 size); 
    E_ERROR_CODE send(const UI_8* msg, UI_32 size, UI_32 priority); 
    E_ERROR_CODE unlink(); 

private: 
    mqd_t Descriptor; 
    B_8 Wait; 
    UI_8 Name[256] = {}; 
    int PreErrno; 
    UI_32 CallCounter; 

    void incr_counter(); 

}; 
