#include<stdlib.h>
#include<stdio.h>
#include<math.h>

#define DIMX 10
#define DIMY 5

#define SWEEP 10

void inizializza_griglia(int griglia[DIMX][DIMY])
{
    for(int j=0; j<DIMY; j++)
    {
      for(int i=0; i<DIMX; i++)
	{
	  griglia[i][j]=i+j;
	}
    }
}


void copia_griglia(int griglia[DIMX][DIMY], int griglia_parziale[DIMX][DIMY])
{
    for(int j=0; j<DIMY; j++)
    {
      for(int i=0; i<DIMX; i++)
	{
	  griglia_parziale[i][j]=griglia[i][j];
	}
    }
}

void sovrascrivi_griglia(int griglia[DIMX][DIMY], int griglia_parziale[DIMX][DIMY])
{

  int direzione=4;
    for(int j=0; j<DIMY; j++)
    {
      for(int i=0; i<DIMX; i++)
	{
	  griglia[i][j]-=griglia_parziale[i][j]; //toglie i camminatori che erano in i j ad inizio passo da griglia[i][j]
	  
	  for(int n=0; n<griglia_parziale[i][j]; n++) //sposta ogni camminatore da ogni cella, una cella alla volta
	    {
	      direzione=floor(4*drand48());
	      switch(direzione)
		{
		case 0: //direzione=0 indica sopra
		  griglia[i][j+1]++;
		  break;
		case 1: //direzione=1 indica destra
		  griglia[i+1][j]++;
		  break;
		case 2: //direzione=2 indica sotto
		  griglia[i][j+1]++;
		  break;
		case 3: //direzione=3 indica sinistra
		  griglia[i+1][j]++;
		  break;
		default:
		  fprintf(stderr,"Direzione %d non riconosciuta\n", direzione); //altre direzioni non sono previste
		  return 1;
		  break;
		}
	    }
	}
    }
}

void stampa_griglia(int griglia[DIMX][DIMY])
{
  for(int j=0; j<DIMY; j++)
    {
      for(int i=0; i<DIMX; i++)
	{
	  printf("|%5.i",griglia[i][j]);
	}
      printf("|\n");
    }
}

int main(int argc, char** argv)
{
  if(argc!=2) //verifica argomenti
    {
      fprintf(stderr,"Uso: %s seed\n", argv[0]);
      return 1;
    }
  
  srand48(atoi(argv[1])); //impostazione seed da argomento

  int griglia [DIMX][DIMY]={0};
  
  inizializza_griglia(griglia); //cambiare la definizione di inizializza_griglia() per modificare la distribuzione iniziale

  int griglia_parziale [DIMX][DIMY]={0};

  for(int i=0; i<SWEEP; i++)
    {
      copia_griglia(griglia,griglia_parziale);
      sovrascrivi_griglia(griglia,griglia_parziale);
    }

  stampa_griglia(griglia);
  
  return 0;
}
