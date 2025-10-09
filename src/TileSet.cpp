#include "TileSet.h"
#include <iostream>

TileSet::TileSet(int tileWidth, int tileHeight, const char* file)
    : tileSet(file), tileWidth(tileWidth), tileHeight(tileHeight) {
    if(!tileSet.IsOpen()) {
        std::cerr << "Erro ao abrir o arquivo de tileset: " << file << std::endl;
        return;
    }
    int width = tileSet.GetWidth();
    int height = tileSet.GetHeight();
    tileCount = (width / tileWidth) * (height / tileHeight);

}

void TileSet::RenderTile(unsigned index, float x, float y) {
    if (index < tileCount) {
        int col = index % (tileSet.GetWidth() / tileWidth);
        int row = index / (tileSet.GetWidth() / tileWidth);
        int tile_x = col * tileWidth;
        int tile_y = row * tileHeight;
        tileSet.SetClip(tile_x, tile_y, tileWidth, tileHeight);
        tileSet.Render(x*2, y*2, tileWidth, tileHeight, 2.0);
    }
}

int TileSet::GetTileWidth() {
    return tileWidth;
}

int TileSet::GetTileHeight() {
    return tileHeight;
}