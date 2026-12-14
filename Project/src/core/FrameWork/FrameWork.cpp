#include "FrameWork.h"
#include"core/internal/EmpSystems.h"
void FrameWork::Initialize(int kWindowWidth, int kWindowHeight, SceneName scene) {
	(void)scene;
	EmpSystems::GetInstance()->Initialize(kWindowWidth, kWindowHeight);
}


void FrameWork::Run() {
	//必ず最初に初期化する
	FrameWork::Initialize(1280, 720,SceneName::Play);
	//ゲームのメインループ
	while (EmpSystems::GetInstance()->ProcessMessage() == 0) {
		//フレームの開始
		FrameWork::SetScene();
		EmpSystems::GetInstance()->Begin();

		//ゲームのプロセス
		FrameWork::Update();
		FrameWork::Draw();

		//フレームの終了
		EmpSystems::GetInstance()->End();

		//Escを押して終了
		if (FrameWork::EndRequest()) {
			break;
		}

	}

	//インスタンスの解放
	EmpSystems::GetInstance()->Finalize();
}