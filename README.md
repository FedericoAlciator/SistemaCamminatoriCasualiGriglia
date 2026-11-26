Modificare il file SistCammCasuGrig.c per modificare le caratteristiche del sistema (dimensioni, distribuzione iniziale dei camminatori, sweep, stride stampagriglie):
  DIMX: macro, intero positivo, una dimensione della griglia
  DIMY: macro, intero positivo, l'altra dimensione della griglia
  SWEEP: macro, intero positivo, numero di passi totali fatti da ciascun camminatore
  STRIDE: macro, intero positivo, ogni quanti passi fatti da ciascun camminatore stampa le informazione
  STAMPAGRIGLIE: macro, intero, se ==0 non stampa le griglie, ma solo i dati aggregati (ex: l'entropia), se !=0 stampa anche il microstato corrente del sistema
  long int inizializza_griglia(int griglia[DIMX][DIMY]): funzione, modificala per impostare la distribuzione iniziale desiderata, deve restituire N, il numero di camminatori del sistema
A meno che non si vogliano aggiungere feature non dovrebbe servire modificare il resto di SistCammCasuGrig.c.
Il programma prende un argomento, il seed dello pseudo-generatore di numeri casuali.
