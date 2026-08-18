#pragma once

#include "Common.h" 
#include <string.h> 

class Shared_mem 
{ 

public: 
    Shared_mem(); 
    virtual ~Shared_mem(); 

    E_ERROR_CODE open(const UI_8* name, B_8 create, E_ACCESS_MODE access_mode, UI_32 size, void** addr); 
    E_ERROR_CODE unmap(); 
    E_ERROR_CODE unlink(); 

private: 
    UI_8 Name[256] = {}; 
    void* Address; 
    size_t Size; 
};
