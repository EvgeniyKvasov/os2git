#define INCL_DOSFILEMGR
#include <os2.h>
#include <iostream.h>
#include <stdio.h>
#include <string.h>
#include "rm.hpp"

int cmd_rm(const char* filename){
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
		DosDelete((PSZ)filename);
		cout << "rm '" << filename << "'" << endl;
	}
	
	return 0;
}