#include<stdlib.h>
#include<stdio.h>
#include<math.h>

#define DIMX 10
#define DIMY 5
#define SWEEP 10000

#define STRIDE 1000

void inizializza_griglia(int griglia[DIMX][DIMY])
{
  for(int j=0; j<DIMY; j++)
    {
      for(int i=0; i<DIMX; i++)
	{
	  griglia[i][j]=i-j;
	  if (griglia[i][j]<0) //camminatori negativi non sono contemplati
	    {
	      griglia[i][j]=0;
	    }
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

void sovrascrivi_griglia(int griglia[DIMX][DIMY], int griglia_parziale[DIMX][DIMY]) //mantenendo griglia_parziale allo stato originario modifica griglia facendo muovere ogni camminatore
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
	      //printf("Direzione: %d\n",direzione); //serve per test
	      switch(direzione)
		{
		case 0: //direzione==0 indica sopra
		  if(j!=0)
		    {
		      griglia[i][j-1]++;
		    }
		  else
		    {
		      griglia[i][j]++;
		    }
		  break;
		case 1: //direzione==1 indica destra
		  if(i!=DIMX-1)
		    {
		      griglia[i+1][j]++;
		    }
		  else
		    {
		      griglia[i][j]++;
		    }
		  break;
		case 2: //direzione==2 indica sotto
		  if(j!=DIMY-1)
		    {
		      griglia[i][j+1]++;
		    }
		  else
		    {
		      griglia[i][j]++;
		    }
		  break;
		case 3: //direzione==3 indica sinistra
		  if(i!=0)
		    {
		      griglia[i-1][j]++;
		    }
		  else
		    {
		      griglia[i][j]++;
		    }
		  break;
		default:
		  fprintf(stderr,"Direzione %d non riconosciuta\n", direzione); //altre direzioni non sono previste
		  break;
		}
	    }
	}
    }
}

void stampa_griglia(int griglia[DIMX][DIMY],int passo)
{
  printf("Griglia dopo %d passi:\n",passo);
  for(int j=0; j<DIMY; j++)
    {
      for(int i=0; i<DIMX; i++)
	{
	  printf("|%5.i",griglia[i][j]);
	}
      printf("|\n");
    }
  printf("\n");
}

int main(int argc, char** argv)
{
  if(argc!=2) //verifica argomenti
    {
      fprintf(stderr,"Uso: %s seed\n", argv[0]);
      return 1;
    }

  if(DIMX<1 || DIMY<1 || SWEEP<1 || STRIDE<1 || DIMX!=(int)DIMX || DIMY!=(int)DIMY || SWEEP!=(int)SWEEP || STRIDE!=(int)STRIDE)
    {
      fprintf(stderr,"Verificare la validità delle macro\n");
      return 1;
    }
  
  srand48(atoi(argv[1])); //impostazione seed da argomento

  int griglia [DIMX][DIMY]={0};
  
  inizializza_griglia(griglia); //cambiare la definizione di inizializza_griglia() per modificare la distribuzione iniziale

  stampa_griglia(griglia,0); //stampa condizione iniziale
  
  int griglia_parziale [DIMX][DIMY]={0};

  for(int i=0; i<SWEEP; i++)
    {
      copia_griglia(griglia,griglia_parziale);
      sovrascrivi_griglia(griglia,griglia_parziale);
      if(i%STRIDE==0)
	{
	  stampa_griglia(griglia,i+1);
	}
    }
  stampa_griglia(griglia,SWEEP);
  return 0;
}
