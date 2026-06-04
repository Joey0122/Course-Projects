#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#define MAX_WORD 15000
#define WORD_LENGTH 5
char wordlist[MAX_WORD][WORD_LENGTH+1];
char solution[WORD_LENGTH+1];
char result[WORD_LENGTH+1];
char guess[WORD_LENGTH+1];
typedef struct{
    char letter;
    int location;
}same;
int s=0;
same sum[100];
typedef char* (*Player)(const char lastResult[WORD_LENGTH + 1]);
void readWordlist(){
    FILE *pfile=fopen("wordlist.txt","r");
    for (int i=0;i<MAX_WORD;++i){
        fscanf(pfile,"%s",wordlist[i]);
    }
    fclose(pfile);
}
void selectSolution(){
    int idx=rand()%MAX_WORD;
    strcpy(solution,wordlist[idx]);
}
void checkWord(char *Solution,char *Guess){
        for (int i=0;i<5;++i){
        
        if (Solution[i]==Guess[i]){
            result[i]='G';
        }
        else{
            int found=0,flag=0;
            for (int n=0;n<5;++n){
                int ifexist=0;
                if (Solution[n]==Guess[i] && Solution[n]!=Guess[n]){
                    for (int j=0;j<s;++j){
                        if (sum[j].letter==Guess[i]&&sum[j].location==n) ifexist=1;
                        
                    }
                    if (ifexist==0 && flag==0){
                        sum[s].letter=Guess[i];
                        sum[s].location=n;
                        s+=1;
                        found=1;
                        flag=1;
                    }
                } 
            }
              
            if (found==1) result[i]='Y';
            else result[i]='B';
        }
    }
}
void player_random() {
    int i=rand()%MAX_WORD;
    strcpy(guess,wordlist[i]);
}

int main(){
    srand(time(NULL));
    readWordlist();
    selectSolution();
    printf("%s\n",solution);
    char lastResult[WORD_LENGTH+1];
    for (int a=0;a<10;++a){
        
        printf("Round%d\nEnter your guess:",a+1);
        player_random();
        printf("%s\n",guess);
        checkWord(solution,guess);
        printf("%s\n",result);
        if (result=="GGGGG"){
            printf("Congratulations!You have guessed the word!\nYou fet %d points",11-a);
        }
        strcpy(lastResult,result);
    }
    
    
    return 0;
}