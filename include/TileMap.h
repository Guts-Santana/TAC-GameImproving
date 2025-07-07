#ifndef TILEMAP_H
#define TILEMAP_H


#include "Component.h"
#include "TileSet.h"
#include <vector>
#include <memory>

class TileMap : public Component {

    private:
        std::vector<int> tileMatrix;
        std::unique_ptr<TileSet> tileSet;
        int mapWidth;
        int mapHeight;
        int mapDepth;
    public:
        TileMap(GameObject&, const char*, TileSet*);
        void Load(const char*);
        void SetTileSet(TileSet*);
        int& At(int x, int y, int z = 0);
        void Render() override;
        void RenderLayer(int, float);
        int GetWidth() const;
        int GetHeight() const;
        int GetDepth() const;

        void Update(float) override {}
        bool Is(const char* type) const override{return (strcmp(type, "TileMap") == 0);}

};

#endif