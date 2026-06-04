#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
typedef struct{
    char letter;
    int location;
}same;
int s=0;
same sum[100];
int main(){
    char solution[6],guess[6],result[6];
    
    scanf("%s %s",solution,guess);
    
    
    for (int i=0;i<5;++i){
        
        if (solution[i]==guess[i]){
            result[i]='G';
        }
        else{
            int found=0,flag=0;
            for (int n=0;n<5;++n){
                int ifexist=0;
                if (solution[n]==guess[i] && solution[n]!=guess[n]){
                    for (int j=0;j<s;++j){
                        if (sum[j].letter==guess[i]&&sum[j].location==n) ifexist=1;
                        
                    }
                    if (ifexist==0 && flag==0){
                        sum[s].letter=guess[i];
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
        printf("%c",result[i]);
    }
    

    return 0;
}