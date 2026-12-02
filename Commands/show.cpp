#include <iostream.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "show.hpp"

int cmd_show(const char* hex){
    if(strlen(hex) < 40){
        cout << "Invalid 40-char SHA-1 !" << endl;
        return 1;
    }
    
    char objPath[256];
    sprintf(objPath, ".git\\objects\\%.2s\\%s", hex, hex + 2);
    
	FILE* f;
	f = fopen(objPath, "rb");
    if(!f){
        cout << "Object " << hex << " not found!" << endl;
        return 1;
    }
    
    fseek(f, 0, SEEK_END);
    long total = ftell(f);
    fseek(f, 0, SEEK_SET);
    
    char* raw = (char*)malloc(total + 1);
    fread(raw, 1, total, f);
    raw[total] = 0; 
    fclose(f);
    
    char* body = raw + strlen(raw) + 1;
    
    cout << "Object: " << raw << endl;
    cout << "----------------------------------------" << endl;
    cout << body << endl;
    
    free(raw);
    
    return 0;
}