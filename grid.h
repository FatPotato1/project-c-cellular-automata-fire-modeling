#ifndef GRID_H
#define	GRID_H

typedef struct Grid{
int nrows;
int ncols;
char **cells;
int **time;
}Grid;
Grid * update(Grid *);
#endif
