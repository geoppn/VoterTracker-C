#include"structs.h"
#include<stdlib.h>
#include<string.h>
#include<stdio.h>
#include"LinHash.h"

int insertFromOverflow = 0; // FLAG TO CHECK IF INSERTION IS FROM OVERFLOW CONTROL, USED TO SKIP SOME COMMANDS SPECIFIC TO FIRST-TIME ENTRY
extern int keyAmnt; // NUMBER OF KEYS PER BUCKET, -B FLAG

LinHash *initHash() {
    LinHash *hash = malloc(sizeof(LinHash));
    hash->size = 2; // STARTING AMOUNT OF BUCKETS
    hash->level = 0;
    hash->count = 0;
    hash->roundsize=2; // REQUIREMENT FOR FIRST TIME HASH TABLE LEVEL UP
    hash->A = calloc(hash->size, sizeof(Bucket*));
    for (int i = 0; i < 2; i++) {
        hash->A[i] = malloc(sizeof(Bucket));
        hash->A[i]->data = calloc(keyAmnt, sizeof(BucketEntry));
        hash->A[i]->next = NULL;        
    } // ALLOCATE MEMORY FOR 2 INITIAL BUCKETS
    hash->p=0;
    return hash;
}

void insertHashVoter(Voter voter, LinHash* hash){
    Voter* newVoter = malloc(sizeof(Voter)); // ALLOCATE MEMORY FOR A TEMP VOTER TO AVOID OVERWRITTING
    memcpy(newVoter, &voter, sizeof(Voter));
    int index = hashFunction(voter.PIN, hash->level);
    if (index < hash->p || insertFromOverflow==1){ // IF THE INDEX IS LESS THAN THE SPLIT POINTER, HASH AGAIN USING THE NEXT LEVEL
        index = hashFunction(voter.PIN, hash->level+1);
    }
    int full=1;
    for(int i=0;i<keyAmnt;i++){ // CHECK PRIME BUCKET FOR AN EMPTY SPOT
        if(hash->A[index]->data[i].V==NULL){
            hash->A[index]->data[i].V=newVoter;
            hash->A[index]->data[i].P=voter.PIN;
            hash->count++; // SUCCESSFULLY INSERTED
            full=0;
            break;
        }
    }

    if(full==1){ // CHECK OVERFLOW BUCKETS FOR AN EMPTY SPOT
        if(hash->A[index]->next!=NULL){ // IF AN OVERFLOW BUCKET ALREADY EXISTS
            Bucket *temp = hash->A[index]->next; // VARIABLE TO ITERATE THROUGH OVERFLOW BUCKETS
            while(temp != NULL) { // KEEP ACCESSING THE NEXT BUCKET UNTIL THE LAST ONE
                for(int i=0;i<keyAmnt;i++){
                    if(temp->data[i].V==NULL){
                        temp->data[i].V=newVoter; // INSERT THE VOTER WITHIN THE FIRST ENTRY OF THE NEW BUCKET
                        temp->data[i].P=voter.PIN;
                        hash->count++;
                        full=0;
                        break; // SUCCESSFULLY INSERTED
                    }
                }
                if (full==0){
                    break;    
                }
                temp=temp->next; // MOVE ONTO THE NEXT OVERFLOW BUCKET TO SEARCH FOR AN EMPTY SPOT
            } // LAST BUCKET IS REACHED
        }
    }
    if(full==1){ // ALL OVERFLOW BUCKETS ARE FULL, CREATE A NEW ONE
        Bucket *newBucket = (struct Bucket*)malloc(sizeof(Bucket));
        newBucket->data = calloc(keyAmnt, sizeof(BucketEntry));
        newBucket->next=NULL;
        newBucket->data[0].V=newVoter; // INSERT THE VOTER WITHIN THE FIRST ENTRY OF THE NEW BUCKET
        newBucket->data[0].P=voter.PIN;
        Bucket *temp = hash->A[index]; // VARIABLE TO ITERATE THROUGH OVERFLOW BUCKETS
        while(temp->next != NULL) { // KEEP ACCESSING THE NEXT BUCKET UNTIL THE LAST ONE
            temp=temp->next; // MOVE ONTO THE NEXT OVERFLOW BUCKET
        } // LAST BUCKET IS REACHED
        temp->next=newBucket; // INSERT THE NEW BUCKET AT THE END OF THE OVERFLOW BUCKET LIST
        hash->count++; // SUCCESSFULLY INSERTED
    }

    //CHECK LOAD FACTOR

    if((double)hash->count /(double)(hash->size * keyAmnt) > 0.75 && insertFromOverflow==0){ // IF LOAD FACTOR IS GREATER THAN 0.75, OVERFLOW CONTROL
        overflowControl(hash);
    }
    insertFromOverflow=0;
}


void overflowControl(LinHash* hash){ 
    hash->A=realloc(hash->A, (hash->size+1)*sizeof(Bucket*));
    hash->A[hash->size]=malloc(sizeof(Bucket));
    hash->A[hash->size]->data = calloc(keyAmnt, sizeof(BucketEntry));
    hash->A[hash->size]->next=NULL; // ALLOCATE MEMORY AND ITIALIZE THE NEW BUCKET
    hash->size++;
    Bucket *temp = hash->A[hash->p]; // VARIABLE TO ITERATE THROUGH OVERFLOW BUCKETS
    while (temp != NULL){
        for (int i = 0; i < keyAmnt; i++) {
            if (temp->data[i].V !=NULL) {
                Voter copy = *temp->data[i].V;
                temp->data[i].V = NULL;
                temp->data[i].P = -1;
                hash->count--; // DECREASE VOTER COUNT SINCE INSERTION WILL RE-ADD THE VOTER
                insertFromOverflow = 1;
                insertHashVoter(copy, hash);
            }
        }
        temp = temp->next;
    } // ITERATE THROUGH ALL OVERFLOW BUCKETS AND REHASH ALL VOTERS
    hash->p++;
    if((hash->size)==2*hash->roundsize){ // HASH TABLE LEVEL UP CONDITION, IF THE PRIME BUCKETS DOUBLED SINCE THE LAST ROUND
        hash->level++;
        hash->p=0;
        hash->roundsize=hash->size;
    }
}


void freeHash(LinHash *hash) { // FREE ALL BUCKETS AND THEIR DATA
    for (int i = 0; i < hash->size; i++) {
        Bucket *current = hash->A[i];
        while (current != NULL) {
            for (int j = 0; j < keyAmnt; j++) {
                free(current->data[j].V);
            }
            Bucket *temp = current;
            current = current->next;
            free(temp);
        }
    }
    free(hash->A);
    free(hash);
}

Voter* searchHashVoter(int PIN, LinHash* hash){ // SEARCH FOR A VOTER WITHIN THE HASH TABLE
    int index = hashFunction(PIN, hash->level);
    if (index < hash->p){
        index = hashFunction(PIN, hash->level+1);
    } // GET ACCORDING POSITION FOR THE ENTRY WE'RE LOOKING FOR
    Bucket *temp = hash->A[index];
    while (temp != NULL) {
        for (int i = 0; i < keyAmnt; i++) {
            if (temp->data[i].V != NULL && temp->data[i].P == PIN) {
                return temp->data[i].V;
            }
        }
        temp = temp->next;
    } // ITERATE THROUGH ALL OVERFLOW BUCKETS AND SEARCH FOR THE VOTER
    return NULL; // NOT FOUND
}

int hashFunction(int key, int level) { // KEY = VOTERPIN
    return key % ((1<<level)*2); // 1<<hash->level = POWER OF 2^HASH->LEVEL // 2 IS THE INITIAL NUMBER OF BUCKETS
} 

