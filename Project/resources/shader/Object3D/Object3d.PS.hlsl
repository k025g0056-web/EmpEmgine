#include"Object3d.hlsli"
#include"Lighting/Light.hlsli"
#include"Lighting/Lighting.hlsli"

struct Material{
	float4 color;
	int32_t enableLighting;
	float4x4 uvTransform;
	float1 shininess;
};

struct Camera{
	float3 worldPosition;
};

ConstantBuffer<Material> gMaterial : register(b0);
Texture2D<float4> gtexture : register(t0);
SamplerState gSampler : register(s0);
ConstantBuffer<Camera> gCamera : register(b2);

struct PixelShaderOutput{
	float4 color : SV_Target0;
};

PixelShaderOutput main(VertexShaderOutput input){
	PixelShaderOutput output;
	float4 transformedUV = mul(float4(input.texcoord, 0.0f, 1.0f), gMaterial.uvTransform);
	float4 textureColor = gtexture.Sample(gSampler, transformedUV.xy);
	if (gMaterial.enableLighting){
		
		float3 normal = normalize(input.normal);
		float3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
		float3 albedo = gMaterial.color.rgb * textureColor.rgb;
		
		float3 ambientLight = CalcAmbient(albedo);
		float3 directionalLight = CalcDirection(albedo, normal, toEye, gMaterial.shininess);
		float3 pointLight = CalcPoint(albedo, normal, input.worldPosition, toEye, gMaterial.shininess);
		float3 spotLight = CalcSpot(albedo,normal,input.worldPosition);
		
		output.color.rgb = ambientLight + directionalLight + pointLight + spotLight;
		output.color.a = gMaterial.color.a * textureColor.a;
		
	}else{
		output.color = gMaterial.color * textureColor;
		output.color.a = gMaterial.color.a * textureColor.a;
	}
    
	if (textureColor.a == 0.0){
		discard;
	}
    
	if (textureColor.a <= 0.5){
		discard;
	}
    
	if (output.color.a == 0.0){
		discard;
	}
    
	return output;
}
