#define NOMINMAX
#include "Game.h"
#include <time.h>
#include "core/wrapper/EmpEngine.h"
#include "Scene/wrapper/SceneSystem.h"
#include "Interaction/Input/Input.h"
#include "externals/imgui/imgui.h"
#include<algorithm>


GameManager::GameManager() {
    srand(static_cast<unsigned int>(time(nullptr)));
}

void GameManager::Initialize() {
    debugCamera_.Initialize(
        SceneSystem::GetCamera()->GetCameraPosition(),
        SceneSystem::GetCamera()->GetCameraRotate());
    plane_ = EmpEngine::Resource().Model().LoadObjFile("monstarBall", "monstarBall.obj");
    terrainModel_= EmpEngine::Resource().Model().LoadObjFile("terrain", "terrain.obj");
    myCharactorHandle_ = EmpEngine::Resource().Texture().Load("circle.png");
    monsterBall = std::make_unique<I3DModels>();
    monsterBall->Initialize(plane_, "monsterBall");
    terrain_ = std::make_unique<I3DModels>();
    terrain_->Initialize(terrainModel_, "terrain");
}
                       
void GameManager::Update() {
    monsterBall->Update();
    terrain_->Update();
   debugCamera_.Update();
    SceneSystem::GetCamera()->SetCameraPosition(debugCamera_.GetTranslate());
    SceneSystem::GetCamera()->SetCameraRotate(debugCamera_.GetRotate());
   
    EmpEngine::LightGUI();
} 

void GameManager::Draw() {
    monsterBall->Draw();
    terrain_->Draw();
    EmpEngine::DrawLight();
}