#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define DEFAULT_NAME "----UNSET----"

int partita();
int domanda(char*,int);
bool contains(int*, int);

int main() {
    // Presentare una rapida introduzione all'utente con lo scopo del programma
   
    printf("\nIl gioco che andremo a fare oggi sarà un gioco di domande di cultura generale");
    
// Mostrare allʼutente un menu di scelta iniziale tra: A) Iniziare una nuova partita; B) Uscire dal gioco

    char *prompt_scelta = "\nScegli tra:\n\tA) Iniziare una nuova partita\n\tB) Uscire dal gioco";
    char scelta;
    int score = 0;
    //inizializiamo il nome del giocatore
    char nome[512] = DEFAULT_NAME;

//iniziamo un ciclo dove si chiede all'utente di scegliere se iniziare un partita o uscire dal gioco 
    while(true) {
        
        printf("%s\n", prompt_scelta);


        // Ricevere in input la scelta dellʼutente
        printf("\nComunicami la tua scelta: ");
        scanf(" %c", &scelta);

        // Creare o meno una nuova partita in base allʼinput utente
        switch(tolower(scelta)) {
            case 'a':
                if(strcmp(nome, DEFAULT_NAME) == 0) {
                    //inseriamo il nome dell'utente 
                    printf("\nInserisci nome: ");
                    scanf("%s", nome);
                    printf("\n");
                }
                score += partita();
                break;
            case 'b':
                printf("Congratulazioni %s , il tuo risultato è: %d\n", nome, score);
                return 0;
                //se la scelta dell'utente non è compresa tra a) o b) da scelta sbagliata e ricomincia il ciclo 
            default:
                printf("scelta sbagliata\n");
                break;
        }
    }    
}
/* iniziamo la partita (partita è una funzione che non ha nessun valore di input, 
senza input verra eseguita questa funzione e ritornerà un interno (score))*/
int partita() {
    //inizializziamo l'interno score a 0 che incrementerà con l'esecuzione di domanda
    int score = 0;

    score += domanda(
        "Qual'è la capitale dell'Italia?\n\t1) Roma\n\t2) Milano\n\t3) Napoli\n",
        1
    );

    score += domanda(
        "Chi ha dipinto la gioconda?\n\t1) Michelangelo \n\t2) Leonardo da Vinci \n\t3) Raffaello\n",
        2
    );
       score += domanda(
        "Dimmi la capitale della Francia?\n\t1) Marsiglia \n\t2) Lione \n\t3) Parigi\n",
        3
    );
    
    return score;
}


// controlla che l'elemento sia contenuto nell'array
// arr = [1, 2 ,3] | element = 3
bool contains(int *arr, int element) {
    for(int i=0; i<sizeof(arr); i++) {
        if(arr[i] == element) {
            return true;
        }
    }
    return false;
}


// domanda è una funzione che confrotna la risposta dell'utente con la risposta corretta 
int domanda(char *d, int correct) {
    //inizializziamo un array per dare le 3 possibili scelta all'utente 
    int scelta;
    int possible_answers[] = {1, 2, 3};
/*inizializzaimo un ciclo while, dove fa la domanda all'utente, si prende la risposta che da, confonta la scelta con la risposta corretta 
 se la risposta è corretta ritorna a 1 che è un punto per la risposta giusta */
    while(true) {
        printf("%s\nRisposta: ", d);
        scanf("%d", &scelta);

        if(scelta == correct) {
            return 1;
            
        } else if(contains(possible_answers, scelta)) {
            return 0;
        } else {
            printf("Not an option\n");
        }
    }
}