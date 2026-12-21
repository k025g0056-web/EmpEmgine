#pragma once
#include "Interaction/Draw/Shape/Shape.h"
#include "DataModel/ModelData.h"
#include "DataModel/TransForm3d.h"
#include "appObj/Camera/Camera3d/Camera3d.h"
#include <algorithm>
#include <vector>
#include<wrl.h>
#include"DataModel/PipelineSet.h"

enum class CompressAxis {
    X, Y, Z,
};

enum class CompressEasing {
    Linear,
    EaseIn,
    EaseOut,
    EaseInOut,
    Bounce,
};

struct CompressConfig {
    CompressAxis   axis = CompressAxis::Y;
    CompressEasing easing = CompressEasing::Linear;
    float          duration = 1.0f;
    float          delay = 0.0f;
};

class Model : public Shape {
    ModelData   modelData_;
    ModelData   workVertices_;

    // メッシュごとに頂点バッファを持つ
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> meshWvpResource_;
    std::vector<TransformationMatrix*>meshWvpData_;
    std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> vertexResources_;
    std::vector<D3D12_VERTEX_BUFFER_VIEW> vertexBufferViews_;
    std::vector<VertexData*> vertexDataPtrs_; // Map済みポインタをメッシュごとに保持

    float       timer_ = 0.0f;
    float       compressionT_ = 0.0f;
    CompressConfig config_;
    bool        isCompressing_ = false;

    std::vector<D3D12_GPU_DESCRIPTOR_HANDLE> meshTextureHandles_;
    inline static Pipeline* pipeline_ = nullptr;
public:
    void SetModel(ModelData modelData) { modelData_ = modelData; }

    void Initialize(ID3D12Device* device, const int& modelData);
    void StartCompress(const CompressConfig& config);
    bool IsFinished() const { return compressionT_ >= 1.0f; }
    void Update(float dt);
    void UpdateVertices();
    void Draw(
        ID3D12GraphicsCommandList* commandList,
        const Camera3d& camera,
        const Transform3d& transform,const Vector4& color);
    void StartCompression();
    void FinishCompression();

    void ReleaseModel() {
        for (auto& r : vertexResources_) {
            r.Reset();
        }

        meshWvpData_.clear();
        meshWvpResource_.clear();
        vertexResources_.clear();

    }

    static void SetPipeline(Pipeline* pipeline) { pipeline_ = pipeline; }
};