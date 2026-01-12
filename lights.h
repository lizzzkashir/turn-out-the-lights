#ifndef LIGHTS_H
#define LIGHTS_H

#define MAX_SIZE 30

void creat(int size);

void compact();

void makeMove(int x, int y);

void newGame(int size);

bool checkwiner();

void saveggame(const char* filename);

bool loadggame(const char* filename);

int getssize();

int getmmoves();

#endif
