#include"Object3d.hlsli"
#include"Light.hlsli"
struct Material
{
	float4 color;
	int32_t enableLighting;
	float4x4 uvTransform;
	float1 shininess;
};

struct Camera
{
	float3 worldPosition;
};

ConstantBuffer<Material> gMaterial : register(b0);
Texture2D<float4> gtexture : register(t0);
SamplerState gSampler : register(s0);
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);
ConstantBuffer<Camera> gCamera : register(b2);
ConstantBuffer<PointLight> gPointLight : register(b3);
ConstantBuffer<SpotLight> gSpotLight : register(b4);

struct PixelShaderOutput
{
	float4 color : SV_Target0;
};

PixelShaderOutput main(VertexShaderOutput input)
{
	PixelShaderOutput output;
	float4 transformedUV = mul(float4(input.texcoord, 0.0f, 1.0f), gMaterial.uvTransform);
	float4 textureColor = gtexture.Sample(gSampler, transformedUV.xy);
	if (gMaterial.enableLighting){
		float3 normal = normalize(input.normal);
	
		float3 toLight = normalize(-gDirectionalLight.direction);
		float3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
		float NdotL = saturate(dot(normal, toLight));
		float3 halfVector = normalize(toLight + toEye);
		float specularPow = 0.0f;
		if (NdotL > 0.0f)
		{
			specularPow = pow(saturate(dot(normal, halfVector)), max(gMaterial.shininess, 1.0f));
		}
    
		float3 toPointLight = gPointLight.position - input.worldPosition;
		float distanceToPointLight = length(toPointLight);
		float3 pointLightDirection = toPointLight / max(distanceToPointLight, 0.0001f);

		float attenuation = pow(saturate(-distanceToPointLight / gPointLight.radius + 1.0), gPointLight.decay);

		float pointNdotL = saturate(dot(normal, pointLightDirection));

		float3 albedo = gMaterial.color.rgb * textureColor.rgb;
		float3 ambient = albedo * 0.1f;
		float3 diffuse = albedo * gDirectionalLight.color.rgb * NdotL * gDirectionalLight.intensity;
		float3 specular = gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float3(1.0f, 1.0f, 1.0f);
		float3 pointHalfVector = normalize(pointLightDirection + toEye);
		float pointSpecularPow = 0.0f;

		if (pointNdotL > 0.0f){
			pointSpecularPow = pow(saturate(dot(normal, pointHalfVector)),max(gMaterial.shininess, 1.0f));
		}

		float3 baseLight = gPointLight.color.rgb * gPointLight.intensity * attenuation;
		
		float3 pointDiffuse = albedo * baseLight * pointNdotL;

		float3 pointSpecular = baseLight * pointSpecularPow;
        
		float3 spotLightDirectionSurface = normalize(input.worldPosition - gSpotLight.position);
		float1 cosAngle = dot(spotLightDirectionSurface, gSpotLight.direction);
		float1 falloffactor = saturate((cosAngle - gSpotLight.cosAngle) / (1.0f - gSpotLight.cosAngle));
		float3 spotLightColor = gSpotLight.color.rgb * gSpotLight.intensity * attenuation * falloffactor;
		
		output.color.rgb = ambient + diffuse + specular + pointDiffuse + pointSpecular + spotLightColor;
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
