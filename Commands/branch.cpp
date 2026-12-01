#define INCL_DOSFILEMGR
#include <os2.h>
#include <iostream.h>
#include <stdio.h>
#include <string.h>
#include "branch.hpp"

int cmd_branch(int argc, char* argv[]){
	char currentBranch[128];
	
	FILE* f;
	f = fopen(".git\\HEAD", "rb");
	if(f){
		char line[512];
		fgets(line, 512, f);
		line[strcspn(line, "\r\n")] = 0;
		if(strncmp(line, "ref: refs/heads/", 16) == 0){
			strcpy(currentBranch, line + 16);
		}else{
			strcpy(currentBranch, "master");
		}
		
		fclose(f);
	}
	
	if(argc >= 3){
		if(strcmp(argv[2], "-d") == 0){
			if(argc < 4){
				cout << "Enter branch name!" << endl;
				return 1;
			}
			if(strcmp(argv[3], currentBranch) == 0){
				cout << "Can't delete branch '" << argv[3] << "' checked out!" << endl;
				return 1;
			}
			
			char delPath[256];
			sprintf(delPath, ".git\\refs\\heads\\%s", argv[3]);
			if(DosDelete((PSZ)delPath) != 0){
				cout << "Branch named '" << argv[3] << "' not found!" << endl;
				return 1;
			}
			
			cout << "Deleted branch " << argv[3] << endl;
			
			return 0;
		}
		
		char currentRefPath[256];
		sprintf(currentRefPath, ".git\\refs\\heads\\%s", currentBranch);
		
		FILE* fCur;
		fCur = fopen(currentRefPath, "rb");
		if(!fCur){
			cout << "Not a valid object name: '" << currentBranch << "'." << endl;
			return 1;
		}
		
		char headHex[48];
		fgets(headHex, 48, fCur);
		headHex[strcspn(headHex, "\r\n")] = 0;
		fclose(fCur);
		
		if(headHex[0] == 0){
			cout << "Not a valid object name: '" << currentBranch << "'." << endl;
			return 1;
		}
		
		char newRefPath[256];
		sprintf(newRefPath, ".git\\refs\\heads\\%s", argv[2]);
		
		FILE* fCheck;
		fCheck = fopen(newRefPath, "rb");
		if(fCheck){
			fclose(fCheck);
			cout << "A branch named '" << argv[2] << "' has already exists." << endl;
			return 1;
		}
	
		FILE* fNew;
		fNew = fopen(newRefPath, "wb");
		if(fNew){
			fprintf(fNew, "%s\n", headHex);
			fclose(fNew);
		}
		return 0; 
	}
	
	HDIR hdir = HDIR_CREATE;
	FILEFINDBUF3 ffb;
	ULONG count = 1;
	
	APIRET rc = DosFindFirst((PSZ)".git\\refs\\heads\\*", &hdir, FILE_NORMAL, &ffb, sizeof(ffb), &count, FIL_STANDARD);
	while(rc == 0 && count > 0){
		if(strcmp(ffb.achName, currentBranch) == 0){
			cout << "* " << ffb.achName << endl;
		}else{
			cout << "  " << ffb.achName << endl;
		}
		
		count = 1;
		 rc = DosFindNext(hdir, &ffb, sizeof(ffb), &count);
	}
	
	DosFindClose(hdir);
	
	return 0;
}