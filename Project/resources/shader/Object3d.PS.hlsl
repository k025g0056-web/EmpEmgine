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
	float3 normal = normalize(input.normal);
	float3 toLight = normalize(-gDirectionalLight.direction);
	float3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
	float3 reflectedLight = reflect(-toLight, normal);
	float NdotL = saturate(dot(normal, toLight));
	float3 halfVector = normalize(-gDirectionalLight.direction + toEye);
	float specularPow = 0.0f;
	if (NdotL > 0.0f) {
		specularPow = pow(saturate(dot(reflectedLight, halfVector)), max(gMaterial.shininess, 1.0f));
	}
    
    if (gMaterial.enableLighting){
		float3 albedo = gMaterial.color.rgb * textureColor.rgb;
		float3 ambient = albedo * 0.1f;
		float3 diffuse = albedo * gDirectionalLight.color.rgb * NdotL * gDirectionalLight.intensity;
		float3 specular =
        gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float3(1.0f, 1.0f, 1.0f);
		output.color.rgb = ambient + diffuse + specular;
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
