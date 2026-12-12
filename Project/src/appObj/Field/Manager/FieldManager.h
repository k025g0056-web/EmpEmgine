#pragma once
#include"appObj/Field/talent/Wind/WindField.h"
#include<memory>

class FieldManager{
	std::unique_ptr<Field> wind_;

public:
	void Initialize();
	void Finalize();
	void ResetField(std::unique_ptr<Field>& field);

	Field* GetWind() { return wind_.get(); }
};

