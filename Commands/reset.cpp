#define INCL_DOSFILEMGR
#include <os2.h>
#include <iostream.h>
#include <stdio.h>
#include <string.h>
#include "reset.hpp"

int cmd_reset(int argc, char* argv[]){
	 if(strcmp(argv[2], "--soft") == 0){
        if(argc < 4 || strlen(argv[3]) < 40){
            cout << "Specify valid 40-char commit SHA-1 !" << endl;
            return 1;
        }
        
        char objPath[256];
        sprintf(objPath, ".git\\objects\\%.2s\\%s", argv[3], argv[3] + 2);
        
        FILE*  fCheck;
		fCheck = fopen(objPath, "rb");
        if(!fCheck){
            cout << "Commit " << argv[3] << " not found" << endl;
            return 1;
        }
        fclose(fCheck);
        
        FILE* fRef;
		fRef = fopen(".git\\refs\\heads\\master", "wb");
        if(fRef){
            fprintf(fRef, "%s\n", argv[3]);
            fclose(fRef);
            cout << "HEAD is now at " << argv[3] << endl;
            return 0;
        }
        return 1;
    }
	
	    const char* filename = argv[2];
    
    FILE* fIdx;
	fIdx = fopen(".git\\os2index", "rb");
    if(!fIdx){
        cout << "Index not found!" << endl;
        return 1;
    }
    
	FILE* fTmp;
    fTmp = fopen(".git\\os2index.tmp", "wb");
    if(!fTmp){
        fclose(fIdx);
        return 1;
    }
    
    char line[512];
    char copy[512];
    int found = 0;
    
    while(fgets(line, 512, fIdx)){
        strcpy(copy, line);
        char* sp = strchr(copy, ' ');
        if(!sp){
            fputs(line, fTmp);
            continue;
        }
        
        *sp = 0;
        char* fname = sp + 1;
        fname[strcspn(fname, "\r\n")] = 0;
            
        if(strcmp(fname, filename) == 0){
            found = 1;    
            continue;     
        }else{
            fputs(line, fTmp); 
        }
    }
    
    fclose(fIdx);
    fclose(fTmp);
    
    if(!found){
        DosDelete((PSZ)".git\\os2index.tmp"); 
        cout << "Pathspec '" << filename << "' didn't match any files!" << endl;
        return 1;
    }else{
        DosDelete((PSZ)".git\\os2index");
        DosMove((PSZ)".git\\os2index.tmp", (PSZ)".git\\os2index");
        cout << "Unstaged changes after reset: " << filename << endl;
    }
	
	return 0;
}