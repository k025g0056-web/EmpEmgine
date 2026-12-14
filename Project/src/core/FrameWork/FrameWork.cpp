#include "FrameWork.h"
#include"core/internal/EmpSystems.h"
void FrameWork::Initialize(int kWindowWidth, int kWindowHeight, SceneName scene) {
	(void)scene;
	EmpSystems::GetInstance()->Initialize(kWindowWidth, kWindowHeight);
}


void FrameWork::Run() {
	//必ず最初に初期化する
	Initialize(1280, 720,SceneName::Play);
	//ゲームのメインループ
	while (EmpSystems::GetInstance()->ProcessMessage() == 0) {
		//フレームの開始
		SetScene();
		EmpSystems::GetInstance()->Begin();

		//ゲームのプロセス
		Update();
		Draw();

		//フレームの終了
		EmpSystems::GetInstance()->End();

		//Escを押して終了
		if (EndRequest()) {
			break;
		}

	}

	//インスタンスの解放
	EmpSystems::GetInstance()->Finalize();
}