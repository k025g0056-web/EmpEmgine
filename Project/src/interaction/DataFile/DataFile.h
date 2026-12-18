#pragma once
#include"Load/Load.h"
#include"Save/Saver.h"
class DataFile{
	Loader load_;
	Saver save_;
public:
	Loader Load() { return load_; }
	Saver Save() { return save_; }
};

