#include <stdio.h>
#include <stdlib.h>
#include "scores.h"

void loadScores(int scores[],int* count){
    *count = 0;
    FILE* file = fopen("scores.txt","r");
    if(!file){
        return;
    }
    while(*count < 10 && fscanf(file,"%d",&scores[*count]) == 1){
        (*count)++;
    }
    fclose(file);
}

void saveScores(int scores[], int count){
    FILE* file = fopen("scores.txt","w");
    if(!file){
        return;
    }
    for(int i = 0; i < count; i++){
        fprintf(file,"%d\n",scores[i]);
    }
    fclose(file);
}

void updateScores(int newScore) {
    int scores[10],count;
    loadScores(scores,&count);
    int i;
    for(i=0;i<count && scores[i]>newScore;i++);
    if(i<10){
        for(int j=(count<10?count:9); j>i;j--){
            scores[j]=scores[j-1];
        }
        scores[i]=newScore;
        if(count<10) count++;
    }
    else if(count<10) {
        scores[count++]=newScore;
    }
    saveScores(scores,count);
}