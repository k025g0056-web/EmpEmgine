#include "ManagementSpotLight.h"
#include"externals/imgui/imgui.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"
#include"core/wrapper/EmpEngine.h"
#include<numbers>

void ManagementSpotLight::Initialize(ID3D12Device* device) {
	spotLightResource_ =
		DX12Mechanics::CreateBufferResource(device, sizeof(SpotLight), 256);

	spotLightResource_->Map(
		0, nullptr, reinterpret_cast<void**>(&spotLightData_));
	InitialParam();
}

void ManagementSpotLight::InitialParam() {
	if (!EmpEngine::Data().Load().json(spotLightData_->color, "Light", "SpotLight/color")) {
		spotLightData_->color = { 1, 1, 1, 1 };
	}

	if (!EmpEngine::Data().Load().json(spotLightData_->position, "Light", "SpotLight/position")) {
		spotLightData_->position = { 0, 2, -2 };
	}

	if (!EmpEngine::Data().Load().json(spotLightData_->intensity, "Light", "SpotLight/intensity")) {
		spotLightData_->intensity = 1.0f;
	}

	if (!EmpEngine::Data().Load().json(spotLightData_->direction,"Light","SpotLight/direction")) {
		spotLightData_->direction = { 0.0f,0.0f,0.0f };
	}

	if (!EmpEngine::Data().Load().json(spotLightData_->distance, "Light", "SpotLight/distance")) {
		spotLightData_->distance = 4.0f;
	}
	
	if (!EmpEngine::Data().Load().json(spotLightData_->decay, "Light", "SpotLight/decay")) {
		spotLightData_->decay = 0.0f;
	}

	if (!EmpEngine::Data().Load().json(spotLightData_->cosAngle,"Light","SpotLight/cosAngle")) {
		spotLightData_->cosAngle = 0.0f;
	}

	if (!EmpEngine::Data().Load().json(spotLightData_->cosFallofset,"Light","SpotLight/cosFallofSet")) {
		spotLightData_->cosFallofset = cosf(15.0f * std::numbers::pi_v<float> / 180.0f);
	}
}

void ManagementSpotLight::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("spot Light");
	ImGui::Separator();
	ImGui::DragFloat4("color", &spotLightData_->color.x, 0.01f, 0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load Color")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->color, "Light", "SpotLight/color")) {
			spotLightData_->color = { 1, 1, 1, 1 };
		}
	}

	if (ImGui::Button("Save Color")) {
		EmpEngine::Data().Save().json(spotLightData_->color, "Light", "SpotLight/color");
	}

	ImGui::Separator();
	ImGui::DragFloat3("position", &spotLightData_->position.x, 0.01f, -1000.0f, 1000.0f, "%.3f", 0);
	if (ImGui::Button("Load position")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->position, "Light", "SpotLight/position")) {
			spotLightData_->position = { 0, 2, -2 };
		}
	}

	if (ImGui::Button("Save position")) {
		EmpEngine::Data().Save().json(spotLightData_->position, "Light", "SpotLight/position");
	}

	ImGui::Separator();
	ImGui::DragFloat("intensity", &spotLightData_->intensity, 0.01f, 0.0f, 10.0f, "%.3f", 0);
	if (ImGui::Button("Load intensity")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->intensity, "Light", "SpotLight/intensity")) {
			spotLightData_->intensity = 1.0f;
		}
	}

	if (ImGui::Button("Save intensity")) {
		EmpEngine::Data().Save().json(spotLightData_->intensity, "Light", "SpotLight/intensity");
	}

	ImGui::Separator();
	ImGui::DragFloat3("direction", &spotLightData_->direction.x, 0.01f, -1.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load direction")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->direction, "Light", "SpotLight/direction")) {
			spotLightData_->direction = { 0.0f, 0.0f, 0.0f };
		}
	}

	if (ImGui::Button("Save direction")) {
		EmpEngine::Data().Save().json(spotLightData_->direction, "Light", "SpotLight/direction");
	}

	ImGui::Separator();
	ImGui::DragFloat("distance", &spotLightData_->distance, 0.01f, 0.0f, 100.0f, "%.3f", 0);
	if (ImGui::Button("Load distance")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->distance, "Light", "SpotLight/distance")) {
			spotLightData_->distance = 4.0f;
		}
	}

	if (ImGui::Button("Save distance")) {
		EmpEngine::Data().Save().json(spotLightData_->distance, "Light", "SpotLight/distance");
	}

	ImGui::Separator();
	ImGui::DragFloat("decay", &spotLightData_->decay, 0.01f, 0.0f, 10.0f, "%.3f", 0);
	if (ImGui::Button("Load decay")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->decay, "Light", "SpotLight/decay")) {
			spotLightData_->decay = 0.0f;
		}
	}

	if (ImGui::Button("Save decay")) {
		EmpEngine::Data().Save().json(spotLightData_->decay, "Light", "SpotLight/decay");
	}

	ImGui::Separator();
	ImGui::DragFloat("cosAngle", &spotLightData_->cosAngle, 0.01f, -1.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load cosAngle")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->cosAngle, "Light", "SpotLight/cosAngle")) {
			spotLightData_->cosAngle = 0.0f;
		}
	}

	if (ImGui::Button("Save cosAngle")) {
		EmpEngine::Data().Save().json(spotLightData_->cosAngle, "Light", "SpotLight/cosAngle");
	}

	ImGui::Separator();
	ImGui::DragFloat("cosFallofset", &spotLightData_->cosFallofset, 0.01f, -1.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load cosFallofset")) {
		if (!EmpEngine::Data().Load().json(spotLightData_->cosFallofset, "Light", "SpotLight/cosFallofSet")) {
			spotLightData_->cosFallofset = cosf(15.0f * std::numbers::pi_v<float> / 180.0f);
		}
	}

	if (ImGui::Button("Save cosFallofset")) {
		EmpEngine::Data().Save().json(spotLightData_->cosFallofset, "Light", "SpotLight/cosFallofSet");
	}

	ImGui::Separator();
	ImGui::End();
#endif // USE_IMGUI

}

void ManagementSpotLight::DrawCall(ID3D12GraphicsCommandList* commandList) {
	commandList->SetGraphicsRootConstantBufferView(
		6, spotLightResource_->GetGPUVirtualAddress());
}

void ManagementSpotLight::Release() {
	if (spotLightResource_) {
		spotLightResource_.Reset();
		spotLightResource_ = nullptr;
		spotLightData_ = nullptr;
	}
}

Vector3 ManagementSpotLight::GetDirection() {
	return spotLightData_->position;
}