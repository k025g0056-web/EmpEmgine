#include "FieldManager.h"

void FieldManager::Initialize() {
	wind_ = std::make_unique<WindField>();
	wind_->Initialize(
		Vector3{ 15.0f, 0.0f, 0.0f },
		AABB{ { -1.0f, -1.0f, -1.0f },{ 1.0f, 1.0f, 1.0f } });
}

void FieldManager::ResetField(std::unique_ptr<Field>& field) {
	if (field) {
		field.reset();
		field = nullptr;
	}
}

void FieldManager::Finalize() {
	ResetField(wind_);
}

Field* FieldManager::GetWind() {
	return wind_.get(); 
}