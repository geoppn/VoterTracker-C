#pragma once
#include"structs.h"


LinHash *initHash();
void freeHash(LinHash*);
int hashFunction(int, int);
void insertHashVoter(Voter, LinHash*);
Voter* searchHashVoter(int, LinHash*);
void overflowControl(LinHash*);

