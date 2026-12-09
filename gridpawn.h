#pragma once

#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Gridpawn{
    bool isActive;

    Vector3 position;
    Vector3 velocity;
    Vector3 targetPos;

    float moveVector;
    float targetVector;

    float strafeSpeed;
    float fallAccel;
    float fallSpeed;
    float fallSpeedCap;

    float height;
    float width;
    float size;
    BoundingBox bb;
    Color color;
    Color bbColor;

    Ray rayLeft;
    Ray rayRight;
    float aimSpeed;
    int aimLimitX;
    int aimLimitY;
    Vector3 aimTargetL;
    Vector3 aimTargetR;

} Gridpawn;

Gridpawn* Gridpawn_Construct(){
    Gridpawn* obj = (Gridpawn*)malloc(sizeof(Gridpawn));
    obj->isActive = false;

    obj->position = (Vector3){0,0,0};
    obj->velocity = (Vector3){0,0,0};
    obj->targetPos = (Vector3){0,0,0};

    obj->strafeSpeed = 0.035f;
    obj->fallAccel = 0.00001f;
    obj->fallSpeed = 0;
    obj->fallSpeedCap = 0.0002f;

    obj->bb.min = (Vector3){0,0,0};
    obj->bb.max = (Vector3){0,0,0};

    obj->size = 1;
    obj->width = 1;
    obj->height = 1;

    obj->color = BLACK;
    obj->bbColor = WHITE;

    obj->aimSpeed = 0.1f;
    obj->aimLimitX = 8;
    obj->aimLimitY = 4;
    obj->rayLeft.position = (Vector3){0,0,0};
    obj->rayLeft.direction = (Vector3){5,0,0};
    obj->rayRight.position = (Vector3){0,0,0};
    obj->rayRight.direction = (Vector3){5,0,0};
    obj->aimTargetL = (Vector3){5,0,0};
    obj->aimTargetR = (Vector3){5,0,0};

    return obj;
}

void Gridpawn_Spawn(Gridpawn* obj, Vector3 newPos){
    obj->isActive = true;
    obj->position = newPos;
}

void Gridpawn_Destroy(Gridpawn* obj){
    if (!obj->isActive) return;
    obj->isActive = false;
}

void Gridpawn_Update(Gridpawn* obj, float deltaTime){
    if (!obj->isActive) return;

    // fall, clamp forward/backward speed
    obj->fallSpeed += obj->fallAccel;
    if (obj->fallSpeed > obj->fallSpeedCap) obj->fallSpeed = obj->fallSpeedCap;
    
    obj->velocity.x += obj->fallSpeed;
    obj->position = Vector3Add(obj->position, obj->velocity);

    obj->bb.min = (Vector3){obj->position.x - obj->width / 2,
                            obj->position.y - obj->height / 2,
                            obj->position.z - obj->width / 2};

    obj->bb.max = (Vector3){obj->position.x + obj->width / 2, 
                            obj->position.y + obj->height / 2, 
                            obj->position.z + obj->width / 2};
    
    obj->rayLeft.position = Vector3Add(obj->position, (Vector3){0, -0.1f, -0.1f});
    obj->rayRight.position = Vector3Add(obj->position, (Vector3){0, -0.1f, 0.1f});
    
}

void Gridpawn_Reset(Gridpawn* obj){
    obj->position = (Vector3){-4,2,0};
    obj->targetPos = (Vector3){-4,2,0};

    obj->bb.min = (Vector3){0,0,0};
    obj->bb.max = (Vector3){0,0,0};
}

void Gridpawn_Draw(Gridpawn* obj){
    if (!obj->isActive) return;

    //DrawCube(obj->position, obj->size, obj->size, obj->size, obj->color);
    DrawBoundingBox(obj->bb, obj->bbColor);

    // targetPOS debug
    //DrawCubeWires(Vector3Add(obj->targetPos, (Vector3){0,0,-5}), obj->size, obj->size, obj->size, WHITE);

    DrawRay(obj->rayLeft, RED);
    DrawRay(obj->rayRight, RED);

    // draw crosshair
    //DrawCubeWires(obj->rayRight.direction, 0.5f, 0.5f, 0.5f, WHITE);
    DrawCubeWires(Vector3Add(obj->rayRight.position, obj->rayRight.direction), 0.1f, 0.3f, 0.3f, WHITE);
    DrawCubeWires(Vector3Add(obj->rayRight.position, obj->rayRight.direction), 0.05f, 0.1f, 0.1f, WHITE);

    DrawCubeWires(Vector3Add(obj->rayLeft.position, obj->rayLeft.direction), 0.1f, 0.3f, 0.3f, WHITE);
    DrawCubeWires(Vector3Add(obj->rayLeft.position, obj->rayLeft.direction), 0.05f, 0.1f, 0.1f, WHITE);
}