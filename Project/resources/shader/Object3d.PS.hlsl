#include"Object3d.hlsli"
struct Material{
    float4 color;
    int32_t enableLighting;
    float4x4 uvTransform;
	float1 shininess;
};

struct DirectionalLight{
    float4 color;//!<ライトの色
    float3 direction;//!<ライトの向き
    float intensity;//!<輝度
};

struct Camera{
	float3 worldPosition;
};

ConstantBuffer<Material> gMaterial : register(b0);
Texture2D<float4> gtexture : register(t0);
SamplerState gSampler : register(s0);
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);
ConstantBuffer<Camera> gCamera : register(b2);

struct PixelShaderOutput{
    float4 color : SV_Target0;
};

PixelShaderOutput main(VertexShaderOutput input){
    PixelShaderOutput output;
    float4 transformedUV = mul(float4(input.texcoord, 0.0f, 1.0f), gMaterial.uvTransform);
    float4 textureColor = gtexture.Sample(gSampler, transformedUV.xy);
	float3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
	float3 reflectLight = reflect(gDirectionalLight.direction, normalize(input.normal));
	float RdotE = dot(reflectLight, toEye);
	float specularPow = pow(saturate(RdotE), gMaterial.shininess);
    
    if (gMaterial.enableLighting){
		float NdotL = dot(normalize(input.normal), -gDirectionalLight.direction);
		float cos = pow(NdotL * 0.5f + 0.5f, 2.0f);
		float3 diffuse =
        gMaterial.color.rgb * textureColor.rgb * gDirectionalLight.color.rgb * cos * gDirectionalLight.intensity;
		float3 specular =
        gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float3(1.0f, 1.0f, 1.0f);
		output.color.rgb = diffuse * specular;
		output.color.a = gMaterial.color.a * textureColor.a;
	}else{
        output.color = gMaterial.color * textureColor;
        output.color.a = gMaterial.color.a * textureColor.a;
    }
    
    if (textureColor.a == 0.0)
    {
        discard;
    }
    
    if (textureColor.a <= 0.5)
    {
        discard;
    }
    
    if (output.color.a == 0.0)
    {
        discard;
    }
    
    return output;
}