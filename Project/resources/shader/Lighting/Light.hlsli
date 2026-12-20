#ifndef LIGHT_HLSLI
#define LIGHT_HLSLI

struct DirectionalLight
{
	float4 color; //!<ライトの色
	float3 direction; //!<ライトの向き
	float intensity; //!<輝度
};

struct PointLight
{
	float4 color;
	float3 position;
	float intensity;
	float radius;
	float decay;
};

struct SpotLight{
	float4 color;
	float3 position;
	float1 intensity;
	float3 direction;
	float1 distance;
	float1 decay;
	float1 cosAngle;
	float1 cosFallofSet;
};

struct AmbientLight{
	float4 color;
	float intensity;
};

#endif