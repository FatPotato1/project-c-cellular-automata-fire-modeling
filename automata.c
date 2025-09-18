# include <stdio.h>
# include <stdlib.h>
#include "grid.h"

int main(void){
	int steps;
	int nrows;
	int ncols;

	int fire=0;
	int burned=0;
	int soil=0;
	int grass=0;
	int woods=0;

	scanf("%d\n",&steps);
	scanf("%d,%d\n",&nrows,&ncols);
	nrows+=2;
	ncols+=2;


	//Create grid for data, fill garbage with 'X'
	char *A;
	A = (char *)malloc(nrows*ncols*sizeof(char));
	char **mat = (char **) malloc(nrows*sizeof(char *));
	for (int i=0; i<nrows; i++){
		mat[i] = A + i*ncols;
	}
	
	for(int i=0; i<nrows; i++){
		for (int j=0; j<ncols; j++){
			mat[i][j] = 'X';
		}
	}

 	//read all lines, set inner grid, get inital counts
	char *s;
	int nread;
	size_t maxn = nrows;	
	s = (char *) malloc(sizeof(char)*maxn);
	for(int i=1; i<nrows-1; i++){
		
		nread = getline(&s, &maxn, stdin);
		nread-=1;		
		int pos=1;
		
		for(int j=0; j<nread; j++){
		
			if(s[j] == 'f'){
				fire++;
				mat[i][pos]='f';
			}
			if(s[j] == 'b'){
				mat[i][pos]='b';
				burned++;
			}
			if(s[j] == 's'){
				mat[i][pos]='s';
 				soil++;
                          }
			if(s[j] == 'g'){
				mat[i][pos]='g';
 				grass++;	
                          }
			if(s[j] == 'w'){
				mat[i][pos]='w';
 				woods++;
                          }
			if(s[j] == ','){
				pos++;
			
			}
				
		}
	}
	//fill out reflexive boundary data
	
	for (int i=1; i<nrows-1; i++){
		 mat[i][0]=mat[i][1];
		 mat[i][ncols-1] = mat[i][ncols-2];
	}
	for(int i=1; i<ncols-1; i++){
		mat[0][i] = mat[1][i];
		mat[nrows-1][i] = mat[nrows-2][i];
	}

	mat[0][0] = mat[1][1];
	mat[0][ncols-1] = mat[1][ncols-2];
 	mat[nrows-1][0] = mat[nrows-2][1];
 	mat[nrows-1][ncols-1]= mat[nrows-2][ncols-2];

	//time step grid, initial write of time=1
	int *B;
          B = (int *)malloc((nrows)*(ncols)*sizeof(int));
          int **mat2 = (int **) malloc((nrows)*sizeof(int *));
          for (int i=0; i<nrows; i++){
                  mat2[i] = B + i*(ncols);
          }

	
	for(int i=0; i<nrows; i++){
                  for (int j=0; j<ncols; j++){
                          mat2[i][j] = 1;
                  }
          }

	struct Grid * x = malloc(sizeof(Grid));
	x->nrows=nrows;
	x->ncols=ncols;
	x->cells=mat;
	x->time=mat2;
	for(int q = 0; q<steps; q++){
	x = update(x);

	}
	grass=0;
	fire=0;
	burned=0;
	soil=0;
	woods=0;
	for(int i=1; i < nrows-1; i++){
		for (int j=1; j<ncols-1; j++){
			if(x->cells[i][j] == 'f'){
                                  fire++;
                                
                          }
                          if(x->cells[i][j] == 'b'){
                                  burned++;
                          }
                          if(x->cells[i][j] == 's'){
                                  
                                  soil++;
                            }
                          if(x->cells[i][j] == 'g'){
                                  
                                  grass++;
                            }
                          if(x->cells[i][j] == 'w'){
                                  woods++;       
                            }
		}
	}
	printf("count fire: %d\n",fire);
	printf("count burned: %d\n",burned);
	printf("count soil: %d\n",soil);
	printf("count grass: %d\n",grass);
	printf("count woods: %d\n",woods);
	free(s);
	free(A);
	free(mat);
	free(x);
	free(B);
	free(mat2);
	return 0;
	}
