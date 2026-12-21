#include"CameraController.h"
#include"interaction/Input/Input.h"
#include"DataModel/Matrix4x4.h"
#include"externals/imgui/imgui.h"
#include"core/wrapper/EmpEngine.h"

void DebugCamera::Initialize() {
	mouseX = 0;
	mouseY = 0;
	preMouseX = 0;
	preMouseY = 0;
	InitialParam();
}

void DebugCamera::InitialParam() {
	if (!EmpEngine::Data().Load().json(translate_,"Camera","Debug/position")) {
		translate_ = { 0.0f,0.0f,0.0f };
	}

	if (!EmpEngine::Data().Load().json(rotate_,"Camera","Debug/rotate")) {
		rotate_ = { 0.0f,0.0f,0.0f };
	}
}

void DebugCamera::Update() {
	Gui();

	RotateToMat();

	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_W)) {
		translate_ += forward * kSpeed;
	}

	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_A)) {
		translate_ -= right * kSpeed;
	}

	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_S)) {
		translate_ -= forward * kSpeed;
	}

	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_D)) {
		translate_ += right * kSpeed;
	}

	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_E)) {
		translate_ += up * kSpeed;
	}
	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_Q)) {
		translate_ -= up * kSpeed;
	}

	if (Input::GetInstance()->GetKeyBoard()->IsPressVk(MDK_R)) {
		translate_ = { 0.0f,0.0f,-10.0f };
		rotate_ = { 0.26f,0.0f,0.0f };
	}

}

void DebugCamera::RotateToMat() {
	Matrix4x4 rotateMatrix = Rotate(rotate_);

	right = {
		rotateMatrix.m[0][0],
		rotateMatrix.m[0][1],
		rotateMatrix.m[0][2],
	};

	up = {
		rotateMatrix.m[1][0],
		rotateMatrix.m[1][1],
		rotateMatrix.m[1][2],
	};

	forward = {
		rotateMatrix.m[2][0],
		rotateMatrix.m[2][1],
		rotateMatrix.m[2][2],
	};
}

void DebugCamera::Gui() {
#ifdef USE_IMGUI
	ImGui::Begin("Camera");
	
	ImGui::Separator();
	ImGui::DragFloat3("cameraPosition", &translate_.x, 0.01f, -1000.0f, 1000.0f, "%.3f", 0);
	if (ImGui::Button("Load position")) {
		if (!EmpEngine::Data().Load().json(translate_, "Camera", "Debug/position")) {
			translate_ = { 0.0f,0.0f,0.0f };
		}
	}

	if (ImGui::Button("Save position")) {
		EmpEngine::Data().Save().json(translate_, "Camera", "Debug/position");
	}

	ImGui::Separator();
	ImGui::DragFloat3("cameraRotate", &rotate_.x, 0.01f, -10.0f, 10.0f, "%.3f", 0);
	if (ImGui::Button("Load rotate")) {
		if (!EmpEngine::Data().Load().json(rotate_, "Camera", "Debug/rotate")) {
			rotate_ = { 0.0f,0.0f,0.0f };
		}
	}

	if (ImGui::Button("Save rotate")) {
		EmpEngine::Data().Save().json(rotate_, "Camera", "Debug/rotate");
	}

	ImGui::Separator();
	ImGui::End();
#endif // USE_IMGUI
}

Vector3 DebugCamera::GetTranslate() { 
	return translate_;
}

Vector3 DebugCamera::GetRotate() {
	return rotate_; 
}