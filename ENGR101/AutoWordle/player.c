#include "player.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#define MAX_WORDS 15000
#define WORD_LENGTH 5
#define SOLUTION_LENGTH 2500


char lastGuess[WORD_LENGTH+1];

extern char wordList[MAX_WORDS][WORD_LENGTH + 1];
extern int wordCount;
extern char solutionList[SOLUTION_LENGTH][WORD_LENGTH + 1];
extern int solutionCount;






char* player_AI(const char lastResult[WORD_LENGTH + 1]){
    //printf("%s\n",lastGuess);
    char* playerGuess = NULL;
    playerGuess=(char*)malloc((WORD_LENGTH +1)* sizeof(char));
    if (lastResult[0]!=' '){
        char filteredSmallList[MAX_WORDS][WORD_LENGTH + 1];
        int filteredSmallCount = 0;
        
        for (int a = 0; a < solutionCount; a++) {
            int ifcpy=1;
            //printf("%d",ifcpy);
            for (int i = 0; i < WORD_LENGTH; i++) {
                if (lastResult[i]=='Y'){
                    if (solutionList[a][i]==lastGuess[i]) 
                        ifcpy=0;
                    int flag=0;
                    for (int j=0;j<WORD_LENGTH;j++){
                 
                        if (solutionList[a][j]==lastGuess[i]){
                             flag=1;
                        }
                    }
                    if (flag==0) ifcpy=0;
                }
        
                if (lastResult[i] == 'B') {
                    for (int j = 0; j < WORD_LENGTH; j++) {
                        if (solutionList[a][j] ==lastGuess[i]) {
                            int flag=0;
                            for (int k=0;k<WORD_LENGTH;k++)
                                if (lastGuess[k]==solutionList[a][j]&&lastResult[k]!='B') flag=1;
                            if (flag==0) ifcpy= 0;
                        }
                    }
                }
                
                if (lastResult[i] == 'G' && solutionList[a][i] != lastGuess[i]) {
                    ifcpy=0;
                }
            }
            //printf("%d",ifcpy);
            //printf("%s",solutionList[a]);
            if (ifcpy==1) {
                strcpy(filteredSmallList[filteredSmallCount], solutionList[a]);
                filteredSmallCount++;
            }
        }
    
        solutionCount = filteredSmallCount;
        for (int i = 0; i < filteredSmallCount; i++) {
            strcpy(solutionList[i], filteredSmallList[i]);
        }
    }
    //printf("%d",solutionCount);
    strcpy(playerGuess,solutionList[rand() % solutionCount]);
    
    //printf("%s",lastGuess);
    for (int a=0;a<5;a++)
        lastGuess[a]=playerGuess[a];
    
    
    
    return playerGuess;

}
//int main(){
//    
//    
//    loadWords("wordList.txt");
//    loadSolution("answerList.txt");
//    char* selectedSolution = selectSolution();
    

//    printf("Selected Solution: %s\n", selectedSolution);
//    for (int i=0;i<10;i++){
//    char* playerGuess = player_random();
//    char* result=checkWord(selectedSolution, playerGuess);
//    printf("Player Guess: %s\n", playerGuess);
//    printf("Result: %s\n", result);
//    int flag=1;
//    for (int j=0;j<5;j++){
//        if (result[j]=='Y' || result[j]=='B') flag=0;
//    }
//    if (flag){
//        printf("%d",10-i);
//        break;
//    }
    
   
    
    
    
//    filterWords(playerGuess, result,  solutionList, &solutionCount);
//    for (int i=0;i<solutionCount;i++) printf("%s ",solutionList[i]);
//    printf("%d\n",solutionCount);
    
//    printf("\n");
//    }
//    printf("\n\n");

    
//    return 0;
//}
