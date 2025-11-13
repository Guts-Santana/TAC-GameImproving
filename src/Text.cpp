#include "Text.h"
#include "Game.h"
#include "Resources.h"
#include "Camera.h"

Text::Text(GameObject& associated, const char* id, std::string fontFile, int fontSize, TextStyle style, SDL_Color color, std::string text): 
    Component(associated), id(id), fontFile(fontFile), fontSize(fontSize), style(style), text(text), color(color), texture(nullptr)
{
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Text::Update(float dt){}
void Text::Render(){
    if (!texture) return;

    SDL_Rect clipRect = {0, 0, associated.box.w, associated.box.h};
    SDL_Rect destRect;
    destRect.x = associated.box.x;
    destRect.y = associated.box.y;
    destRect.w = clipRect.w;
    destRect.h = clipRect.h;

    SDL_RenderCopyEx(Game::GetInstance().GetRenderer(), texture, &clipRect, &destRect,
                     0, nullptr, SDL_FLIP_NONE);
}
void Text::SetText(std::string text){
    this->text = text;
    RemakeTexture();
}
void Text::SetColor(SDL_Color color){
    this->color = color;
    RemakeTexture();
}
void Text::SetStyle(TextStyle style){
    this->style = style;
    RemakeTexture();
}
void Text::SetFontFile(std::string fontFile){
    this->fontFile = fontFile;
    RemakeTexture();
}
void Text::SetFontSize(int fontSize){
    this->fontSize = fontSize;
    RemakeTexture();
}

void Text::RemakeTexture(){
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    // Cria chave única para a fonte
    std::string fontKey = fontFile + std::to_string(fontSize);
    TTF_Font* font = Resources::GetFont(fontFile, fontSize);

    if (!font) {
        SDL_Log("Falha ao carregar fonte %s", fontFile.c_str());
        return;
    }

    SDL_Surface* surface = nullptr;

    switch (style) {
        case TextStyle::SOLID:
            surface = TTF_RenderText_Solid(font, text.c_str(), color);
            break;
        case TextStyle::SHADED:
            surface = TTF_RenderText_Shaded(font, text.c_str(), color, {0,0,0,255});
            break;
        case TextStyle::BLENDED:
            surface = TTF_RenderText_Blended(font, text.c_str(), color);
            break;
    }

    if (!surface) {
        SDL_Log("Falha ao criar surface do texto: %s", TTF_GetError());
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);
    SDL_FreeSurface(surface);

    if (!texture) {
        SDL_Log("Falha ao criar textura do texto: %s", SDL_GetError());
    }
}

void Text::Start(){
    
}