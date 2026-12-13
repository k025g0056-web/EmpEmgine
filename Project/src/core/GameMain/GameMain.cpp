#include "GameMain.h"
#include"core/wrapper/EmpEngine.h"
#include"Scene/Manager/SceneManager.h"

void GameMain::Run() {
	//必ず最初に初期化する
	FrameWork::Initialize(1280, 720, SceneName::Play);
	//ゲームのメインループ
	while (FrameWork::ProcessMessage() == 0) {
		//フレームの開始
		FrameWork::Begin();

		//ゲームのプロセス
		FrameWork::Process();

		//フレームの終了
		FrameWork::End();

		//Escを押して終了
		if (FrameWork::EndManagement()) {
			break;
		}

	}

	//インスタンスの解放
	FrameWork::Finalize();
}