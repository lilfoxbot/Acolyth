#pragma once

#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>

#include "tandem_common.h"

extern bool myDebug;

typedef enum {
    GT_XY,
    GT_XZ,
    GT_YZ
} GridType;

typedef struct Voxel {
    bool isActive;
    bool isOccupied;

    Vector2 coordinates;
    Vector3 position;
    Vector3 size;
    float stretchTarget;
    BoundingBox bb;
    
    Color color;
    Color defaultColor;
    Color bbColor;
    float fadeSpeed;

    bool isRayHit;
    Vector3 rayHitPoint;
    bool selected;
    Vector3 selectedNormal;
    
} Voxel;

typedef struct VoxelGrid{
    bool isActive;
    GridType gridtype;

    Vector3 position;
    Vector3 targetPosition;
    float lerpSpeed;
    Vector3 velocity;

    int voxelCount;
    struct Voxel* voxels[200];

} VoxelGrid;

typedef struct VoxelChunk{
    bool isActive;

    Vector3 position;

    struct VoxelGrid* voxelGrids[4];

} VoxelChunk;

// #VOXEL functions

Voxel* Voxel_Construct(Vector3 position, Vector2 coordinates) {
    Voxel* voxel = (Voxel*)malloc(sizeof(Voxel));
    voxel->position = position;
    voxel->coordinates = coordinates;
    voxel->size = (Vector3){1,1,1};
    voxel->bb.min = Vector3Add(voxel->position, (Vector3){-0.5f,-0.5f,-0.5f});
    voxel->bb.max = Vector3Add(voxel->position, (Vector3){0.5f,0.5f,0.5f});
    voxel->bbColor = WHITE;
    voxel->defaultColor = GRAY;
    voxel->color = voxel->defaultColor;
    voxel->isActive = false;
    voxel->isOccupied = false;
    voxel->selected = false;
    voxel->isRayHit = false;
    voxel->rayHitPoint = (Vector3){0,0,0};
    voxel->selectedNormal = (Vector3){0,0,0};
    voxel->fadeSpeed = 0.05f;
    voxel->stretchTarget = 1;
    return voxel;
}

void Voxel_Draw(Voxel* voxel) {
    if (voxel == NULL || !voxel->isActive) return;

    // move toward default color
    Vector3 newColor = Vector3Lerp((Vector3){voxel->color.r, voxel->color.g, voxel->color.b},
    (Vector3){voxel->defaultColor.r, voxel->defaultColor.g, voxel->defaultColor.b}, voxel->fadeSpeed);
    voxel->color = (Color){newColor.x, newColor.y, newColor.z, 255};
    
    DrawCube(voxel->position, voxel->size.x, voxel->size.y, voxel->size.z, voxel->color);
    DrawBoundingBox(voxel->bb, voxel->bbColor);
}

void Voxel_Reset(Voxel* voxel){
    if (voxel == NULL) return;

    voxel->bbColor = BLACK;
    voxel->selected = false;
    voxel->isRayHit = false;
    voxel->rayHitPoint = (Vector3){0,0,0};
}

void Voxel_Hit(Voxel* voxel){
    if (voxel == NULL) return;

    voxel->color = WHITE;
    voxel->stretchTarget -= 0.1f;
}

void Voxel_Destroy(Voxel* voxel){
    voxel->isActive = false;
}

// #GRID functions

VoxelGrid* VoxelGrid_Construct(int length, int width, GridType gridtype){
    VoxelGrid* obj = (VoxelGrid*)malloc(sizeof(VoxelGrid));
    obj->isActive = false;
    obj->gridtype = gridtype;

    obj->position = (Vector3){0,0,0};
    obj->targetPosition = (Vector3){0,0,0};
    obj->lerpSpeed = 0.05f;
    obj->velocity = (Vector3){0,0,0};
    obj->voxelCount = 0;
    
    switch(gridtype){
        case GT_XZ:
            for (int x = 0; x < length; x++){
                for (int z = 0; z < width; z++){
                    Voxel* newVoxel = Voxel_Construct((Vector3){obj->position.x + x, obj->position.y, obj->position.z + z}, (Vector2){x, z});
                    newVoxel->isActive = true;
                    Color newColor = {20 * x, 20 * x, 20 * x, 255};
                    newVoxel->defaultColor = newColor;
                    obj->voxels[obj->voxelCount] = newVoxel;
                    obj->voxelCount++;
                }
            }
            break;
        case GT_XY:
            for (int x = 0; x < length; x++){
                for (int y = 0; y < width; y++){
                    Voxel* newVoxel = Voxel_Construct((Vector3){obj->position.x + x, obj->position.y + y, obj->position.z}, (Vector2){x, y});
                    newVoxel->isActive = true;
                    Color newColor = {20 * x, 20 * x, 20 * x, 255};
                    newVoxel->defaultColor = newColor;
                    obj->voxels[obj->voxelCount] = newVoxel;
                    obj->voxelCount++;
                }
            }
            break;
        case GT_YZ:
            for (int y = 0; y < length; y++){
                for (int z = 0; z < width; z++){
                    Voxel* newVoxel = Voxel_Construct((Vector3){obj->position.x, obj->position.y + y, obj->position.z + z}, (Vector2){y, z});
                    newVoxel->isActive = true;
                    Color newColor = {20 * y, 20 * y, 20 * y, 255};
                    newVoxel->defaultColor = newColor;
                    obj->voxels[obj->voxelCount] = newVoxel;
                    obj->voxelCount++;
                }
            }
            break;
        default: break;
    }

    return obj;
}

void VoxelGrid_Update(VoxelGrid* obj, float deltaTime){
    if (!obj->isActive) return;

    obj->position = Vector3Lerp(obj->position, obj->targetPosition, obj->lerpSpeed);

    for (int i = 0; i < obj->voxelCount; i++){
        Voxel_Reset(obj->voxels[i]);

        switch(obj->gridtype){
            case GT_XZ:
                obj->voxels[i]->position = 
                (Vector3){obj->position.x + obj->voxels[i]->coordinates.x,
                        obj->position.y,
                        obj->position.z + obj->voxels[i]->coordinates.y};
                obj->voxels[i]->size.y = MoveToFloat(obj->voxels[i]->size.y, obj->voxels[i]->stretchTarget, 0.1f);
                break;
            case GT_XY:
                obj->voxels[i]->position = 
                (Vector3){obj->position.x + obj->voxels[i]->coordinates.x,
                        obj->position.y + obj->voxels[i]->coordinates.y,
                        obj->position.z};
                obj->voxels[i]->size.z = MoveToFloat(obj->voxels[i]->size.z, obj->voxels[i]->stretchTarget, 0.1f);
                break;
            case GT_YZ:
                obj->voxels[i]->position = 
                (Vector3){obj->position.x,
                        obj->position.y + obj->voxels[i]->coordinates.x,
                        obj->position.z + obj->voxels[i]->coordinates.y};
                obj->voxels[i]->size.x = MoveToFloat(obj->voxels[i]->size.x, obj->voxels[i]->stretchTarget, 0.1f);
                break;
            default: break;
        }
        if (obj->voxels[i]->stretchTarget < 0.1f) obj->voxels[i]->stretchTarget = 0.1f;

        obj->voxels[i]->bb.min = Vector3Add(obj->voxels[i]->position,
            (Vector3){-obj->voxels[i]->size.x/2, -obj->voxels[i]->size.y/2, -obj->voxels[i]->size.z/2});
        obj->voxels[i]->bb.max = Vector3Add(obj->voxels[i]->position,
            (Vector3){obj->voxels[i]->size.x/2, obj->voxels[i]->size.y/2, obj->voxels[i]->size.z/2});
    }
}

void VoxelGrid_Draw(VoxelGrid* obj){
    if (!obj->isActive) return;

    // origin
    if (myDebug){
        DrawLine3D(Vector3Add(obj->position, (Vector3){-1,0,0}), Vector3Add(obj->position, (Vector3){1,0,0}), MAGENTA);
        DrawLine3D(Vector3Add(obj->position, (Vector3){0,-1,0}), Vector3Add(obj->position, (Vector3){0,1,0}), MAGENTA);
        DrawLine3D(Vector3Add(obj->position, (Vector3){0,0,-1}), Vector3Add(obj->position, (Vector3){0,0,1}), MAGENTA);
    }

    for (int i = 0; i < obj->voxelCount; i++){
        Voxel_Draw(obj->voxels[i]);
    }
}

// #CHUNK Functions

VoxelChunk* VoxelChunk_Construct(Vector3 position){
    VoxelChunk* obj = (VoxelChunk*)malloc(sizeof(VoxelChunk));

    // UP
    obj->voxelGrids[0] = VoxelGrid_Construct(5, 5, GT_XZ);
    // DOWN
    obj->voxelGrids[1] = VoxelGrid_Construct(5, 5, GT_XZ);
    // LEFT
    obj->voxelGrids[2] = VoxelGrid_Construct(5, 5, GT_XY);
    // RIGHT
    obj->voxelGrids[3] = VoxelGrid_Construct(5, 5, GT_XY);

    return obj;
}

VoxelChunk* VoxelChunk_Update(VoxelChunk* obj, float deltaTime){

    // UP
    obj->voxelGrids[0]->targetPosition = Vector3Add(obj->position, (Vector3){0,2.5f,0});
    VoxelGrid_Update(obj->voxelGrids[0], deltaTime);
    // DOWN
    obj->voxelGrids[1]->targetPosition = Vector3Add(obj->position, (Vector3){0,-2.5f,0});
    VoxelGrid_Update(obj->voxelGrids[1], deltaTime);
    // LEFT
    obj->voxelGrids[2]->targetPosition = Vector3Add(obj->position, (Vector3){0,-2.5f,0});
    VoxelGrid_Update(obj->voxelGrids[2], deltaTime);
    // RIGHT
    obj->voxelGrids[3]->targetPosition = Vector3Add(obj->position, (Vector3){0,2.5f,0});
    VoxelGrid_Update(obj->voxelGrids[3], deltaTime);

}