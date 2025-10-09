#include "TileMap.h"
#include "GameObject.h"
#include "Camera.h"
#include <iostream>

TileMap::TileMap(GameObject& associated, const char* file, TileSet* tileSetPtr)
    : Component(associated), tileSet(tileSetPtr) {
    Load(file);
}

void TileMap::Load(const char* file) {
    FILE* mapFile = fopen(file, "r");
    if (!mapFile) {
        std::cerr << "Erro ao abrir o arquivo de mapa: " << file << std::endl;
        return;
    }

    if (fscanf(mapFile, "%d , %d , %d ,", &mapWidth, &mapHeight, &mapDepth) != 3) {
        std::cerr << "Erro ao ler dimensões do mapa." << std::endl;
        fclose(mapFile);
        return;
    }
    
    int value;
    char virgula;
    while (fscanf(mapFile, "%d %c", &value, &virgula) == 2) {
        tileMatrix.push_back(value);
    
    }

    if (fscanf(mapFile, "%d", &value) == 1) {
        tileMatrix.push_back(value);
    }

    fclose(mapFile);
}

void TileMap::SetTileSet(TileSet* tileSetPtr) {
    tileSet.reset(tileSetPtr);
}

int& TileMap::At(int x, int y, int z) {
    int index = x + (y * mapWidth) + (z * mapWidth * mapHeight);
    return tileMatrix[index];
}

// void TileMap::Render() {
//     for (int layer = 0; layer < mapDepth; ++layer) {
//         float parallax=1.0;
//         if (layer==0)
//             parallax=0.4;
//         else if(layer==1)
//             parallax=0;
//         RenderLayer(layer, parallax);
//     }
// }

void TileMap::Render() {
    // for (int layer = 0; layer < mapDepth; ++layer) {
    //     float parallax=1.0;
    //     if (layer==0)
    //         parallax=0.4;
    //     else if(layer==1)
    //         parallax=0;
        RenderLayer(0, 0);
    // }
}



void TileMap::RenderLayer(int layer, float parallax) {
    if (tileSet){
        for (int y = 0; y < mapHeight; ++y) {
            for (int x = 0; x < mapWidth; ++x) {
                int tileIndex = At(x, y, layer);
                if (tileIndex >= 0) {
                    float posicaoX = associated.box.x + x * tileSet->GetTileWidth();
                    float posicaoY = associated.box.y + y * tileSet->GetTileHeight();
                    tileSet->RenderTile(tileIndex, posicaoX, posicaoY);
                }
            }
        }
    }
}

int TileMap::GetWidth() const {
    return mapWidth;
}

int TileMap::GetHeight() const {
    return mapHeight;
}

int TileMap::GetDepth() const {
    return mapDepth;
}

void TileMap::ChangeMap(const char* newFile) {
    tileMatrix.clear();   // limpa o mapa antigo
    Load(newFile);        // carrega o novo mapa
}

bool TileMap::IsWalkable(int x, int y, int z) {
    int tile = At(x, y, z);

    if (tile == 1) { // parede
        return false; 
    }
    // if (tile == 34) { // tile especial
    //     testes();  // chama sua função
    // }
    return true; // qualquer outro é andável
}