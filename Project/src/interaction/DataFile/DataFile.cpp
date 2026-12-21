#include "DataFile.h"

Loader DataFile::Load() {
	return load_;
}

Saver DataFile::Save() { 
	return save_;
}