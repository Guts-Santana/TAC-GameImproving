#include "Collider.h"
#include "Component.h"
#include "GameObject.h"
#include "Animation.h"
#include "SpriteRenderer.h"

Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset): Component(associated), scale(scale), offset(offset){

}

void Collider::Update(float dt){

	Rect originalBox=associated.box;
	box.w = originalBox.x * scale.x;
	box.h = originalBox.y * scale.y;

	Vec2 center = originalBox.Center();
	Vec2 rotatedOffset = offset.Rotate(associated.angleDeg * M_PI/180.0f);

	box.x = center.x-box.w/2 + rotatedOffset.x;
	box.y = center.y-box.h/2 + rotatedOffset.y;

}

void Collider::Render() {
#ifdef DEBUG
	Vec2 center( box.Center() );
	SDL_Point points[5];

	Vec2 point = (Vec2(box.x, box.y) - center).Rotate( associated.angleDeg/(180/PI) )
					+ center - Camera::pos;
	points[0] = {(int)point.x, (int)point.y};
	points[4] = {(int)point.x, (int)point.y};
	
	point = (Vec2(box.x + box.w, box.y) - center).Rotate( associated.angleDeg/(180/PI) )
					+ center - Camera::pos;
	points[1] = {(int)point.x, (int)point.y};
	
	point = (Vec2(box.x + box.w, box.y + box.h) - center).Rotate( associated.angleDeg/(180/PI) )
					+ center - Camera::pos;
	points[2] = {(int)point.x, (int)point.y};
	
	point = (Vec2(box.x, box.y + box.h) - center).Rotate( associated.angleDeg/(180/PI) )
					+ center - Camera::pos;
	points[3] = {(int)point.x, (int)point.y};

	SDL_SetRenderDrawColor(Game::GetInstance().GetRenderer(), 255, 0, 0, SDL_ALPHA_OPAQUE);
	SDL_RenderDrawLines(Game::GetInstance().GetRenderer(), points, 5);
#endif // DEBUG
}

bool Collider::Is(const char* type) const{
    return (strcmp(type, "Collider") == 0);
}

void Collider::SetScale(Vec2 scale){
	this->scale = scale;

}
void Collider::SetOffset(Vec2 offset){
	this->offset = offset;

}