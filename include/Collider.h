#ifndef COLLIDER_H
#define COLLIDER_H


#include "Component.h"
#include "Vec2.h"
#include "Rect.h"
#include <cmath>

class Collider: public Component{

	private:
		Vec2 scale;
		Vec2 offset;

	public:
		Collider(GameObject& associated, Vec2 scale={1,1}, Vec2 offset={0,0});
		Rect box;
		void Update(float dt) override;
		void Render() override;
		bool Is(const char*) const override;
		void SetScale(Vec2);
		void SetOffset(Vec2);

};









#endif