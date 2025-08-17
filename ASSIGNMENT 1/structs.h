#pragma once

typedef struct Voter{
    int PIN;
    char l_name[20];
    char f_name[15];
    int p_code;
    char hasVoted;
}Voter;

typedef struct Node{
    Voter *voter;
    struct Node *next;
}Node;

typedef struct BucketEntry{
    int P;
    struct Voter *V;
}BucketEntry;

typedef struct Bucket{
    struct BucketEntry *data;// EACH BUCKET HOLDS KEYAMNT ENTRIES OF PIN|*VOTER
    struct Bucket *next;
}Bucket; 

typedef struct ListNode{
    int pcode; 
    Node *nextn; // POINTS TO NEXT VOTER
    struct ListNode *next; // POINTS TO NEXT PCODE
}ListNode;

typedef struct{
    Bucket **A; // DYNAMICALLY ALLOCATED ARAY OF BUCKETS
    int size; // AMOUNT OF BUCKETS
    int count; // AMOUNT OF VOTERS
    int level;// HASHING LEVEL
    int p; //  SPLIT POINTER INDEX
    int roundsize;
}LinHash;



