#include "Component.h"
#include <string>
#include "SDL2/SDL_ttf.h"
#include "GameObject.h"
#include "SDL_include.h"

#ifndef TEXT_H
#define TEXT_H

// Text rendering styles



class Text: public Component{
public:
    enum TextStyle {
        SOLID,
        SHADED,
        BLENDED
    };
    Text(GameObject& associated, std::string fontFile, int fontSize, TextStyle style, SDL_Color color, std::string text);
    ~Text();
    void Update(float dt);
    void Render();
    bool Is(const char*) const override{};
    void SetText(std::string text);
    void SetColor(SDL_Color color);
    void SetStyle(TextStyle style);
    void SetFontFile(std::string fontFile);
    void SetFontSize(int fontSize);
    private:
    void RemakeTexture();
    std::string fontFile;
    int fontSize;
    TextStyle style;
    SDL_Color color;
    std::string text;
    TTF_Font* font;
    SDL_Texture* texture;
};


#endif