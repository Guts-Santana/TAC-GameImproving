#ifndef TILESET_H
#define TILESET_H

#include "Sprite.h"

class TileSet {
public:
    TileSet(int, int, const char*);
    
    void RenderTile(unsigned index, float x, float y);
    int GetTileWidth();
    int GetTileHeight();

private:
    Sprite tileSet;
    int tileWidth;
    int tileHeight;
    int tileCount;
};

#endif