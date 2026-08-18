#pragma once

#include <string.h> 
#include <semaphore.h> 
#include "Common.h" 

class Smpr 
{ 

public: 
    Smpr(); 
    virtual ~Smpr(); 

    E_ERROR_CODE close(); 
    E_ERROR_CODE getvalue(SI_32* sval); 
    E_ERROR_CODE lock(E_WAIT_TYPE wait, UI_32 usec); 
    E_ERROR_CODE open(const UI_8* name, B_8 create, UI_32 resource_num); 
    E_ERROR_CODE unlink(); 
    E_ERROR_CODE unlock(); 

private: 
    UI_8 Name[256] = {}; 
    int PreErrno; 
    UI_32 CallCounter; 
    sem_t* Sem; 

    void incr_counter(); 

};
