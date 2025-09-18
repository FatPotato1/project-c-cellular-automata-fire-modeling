#include <stdio.h>
#include <stdlib.h>
#include "grid.h"


int total(char c, int i, int j,Grid * z){

	int soil=0, grass=0, woods=0, fire=0, burned=0;
	char x[8];
	
	x[0] = z->cells[i+1][j];
	x[1] = z->cells[i-1][j];
	x[2] = z->cells[i][j+1];
	x[3] = z->cells[i][j-1];
	x[4] = z->cells[i+1][j+1];
	x[5] = z->cells[i-1][j-1];
	x[6] = z->cells[i+1][j-1];
	x[7] = z->cells[i-1][j+1];

	for(int i=0; i<8; i++){
		switch(x[i]){
			case 's':
				soil++;
				break;
			case 'g':
				grass++;
				break;
			case 'w':
				woods++;
				break;
			case 'f':
				fire++;
				break;
			case 'b':
				burned++;
				break;
			}
	}

	
	if(c=='s'){
		return soil;
	}
	if(c=='g'){
		return grass;
	}
	if(c=='w'){
		return woods;
	}
	if(c=='f'){
		return fire;
	}
	if(c=='b'){
		return burned;
	}
}

Grid * update(Grid * z){

	//new grid that will be written to as new states are determined
	 char *A;
          A = (char *)malloc(z->nrows*z->ncols*sizeof(char));
          char **mat = (char **) malloc(z->nrows*sizeof(char *));
          for (int i=0; i<z->nrows; i++){
                  mat[i] = A + i*z->ncols;
          }
 
          for(int i=0; i<z->nrows; i++){
                  for (int j=0; j<z->ncols; j++){
                          mat[i][j] = 'X';
                  }
          }

	//main logic for updating grid
	for(int i=1; i<z->nrows-1; i++){
		for(int j=1; j<z->ncols-1; j++){

		
			char state = z->cells[i][j];
			if(state == 'f'){
				if(z->time[i][j] >=2){
					z->time[i][j]=1;
					mat[i][j]='b';
				}
				else{
					mat[i][j]='f';
					z->time[i][j]+=1;
				}
			}

			//grass logic
			if(state == 'g'){
				int cfire = total('f',i,j,z);
				
				if (cfire>=2){
					mat[i][j]='f';
				}
				else{
					mat[i][j]='g';
			}
			}
			//woods logic
			if(state == 'w'){
		
				int countfire = total('f',i,j,z);
				if(countfire>=4){
					mat[i][j] = 'f';
				}else{
					mat[i][j] = 'w';
				}
			}
			//burned logic
			if(state == 'b'){
				if(z->time[i][j]>=3){
					z->time[i][j] = 1;
					mat[i][j] = 's';
				}else{
					z->time[i][j]++;
					mat[i][j] = 'b';
				}
			}
			//soil logic
			if(state == 's'){
				int csoil = total('g',i,j,z);
				if(csoil>=3){
					mat[i][j] = 'g';
				}else{
					int cwoods = total('w',i,j,z); 
					if(cwoods>=5){
						mat[i][j] = 'w';
						}
					else{
					mat[i][j] = 's';
					}
				}
					}
	}
	}

	for (int i=1; i<z->nrows-1; i++){
                   mat[i][0]=mat[i][1];
                   mat[i][z->ncols-1] = mat[i][z->ncols-2];
          }
          for(int i=1; i<z->ncols-1; i++){
                  mat[0][i] = mat[1][i];
                  mat[z->nrows-1][i] = mat[z->nrows-2][i];
          }


	mat[0][0] = mat[1][1];
          mat[0][z->ncols-1] = mat[1][z->ncols-2];
          mat[z->nrows-1][0] = mat[z->nrows-2][1];
          mat[z->nrows-1][z->ncols-1]= mat[z->nrows-2][z->ncols-2];

	for(int i=0; i<z->nrows; i++){
		for (int j=0; j<z->ncols; j++){
			z->cells[i][j] = mat[i][j];
		}
	}
	free(A);
	free(mat);
	return z;
}

