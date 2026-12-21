#include"core/GameMain/GameMain.h"
#include<memory>

//Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE,LPSTR,int){
	std::unique_ptr<FrameWork> game = std::make_unique<GameMain>();
	game->Run();
	return 0;
}