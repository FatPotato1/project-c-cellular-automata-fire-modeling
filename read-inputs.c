# include <stdio.h>
# include <stdlib.h>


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

	int *A = (int *)malloc(nrows*ncols*sizeof(int));
	int **mat = (int **) malloc(nrows*sizeof(int *));
	for (int i=0; i<nrows; i++){
		mat[i] = A + i*ncols;
	}

	char *s;
	int nread;
	size_t maxn = nrows+5;	
		

	s = (char *) malloc(sizeof(char)*maxn);
	for(int i=0; i<nrows; i++){
		nread = getline(&s, &maxn, stdin);
		nread-=1;	
		int pos=0;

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
	printf("initial count fire: %d\n",fire);
	printf("initial count burned: %d\n",burned);
	printf("initial count soil: %d\n",soil);
	printf("initial count grass: %d\n",grass);
	printf("initial count woods: %d\n",woods);
	free(s);
	free(A);
	free(mat);
	return 0;
	}
