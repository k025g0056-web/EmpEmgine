#pragma once
#include"DataModel/TransForm3d.h"
#include"DataModel/Matrix4x4.h"

class Camera3d {
	Transform3d cameraTransform;
	Matrix4x4 ViewProjection;
	Matrix4x4 ViewProjectionSprite;
	Transform3d prevCameraTransform_;
	bool isDirty_ = true; // 初回は必ずWVP計算させる
public:
	void Initialize();
	void Update(int kWindowWidth, int kWindowHeight);
	Matrix4x4 GetWvp(const Transform3d& transform) const ;
	Matrix4x4 GetWvpSprite(const Transform3d& transform) const;
	Vector3& GetCameraPosition();
	Vector3& GetCameraRotate();
	void SetCameraPosition(Vector3 position);
	void SetCameraRotate(Vector3 rotate);
	bool IsDirty() const;
};