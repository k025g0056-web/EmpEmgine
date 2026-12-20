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
ConstantBuffer<AmbientLight> gAmbientLight : register(b5);

struct PixelShaderOutput
{
	float4 color : SV_Target0;
};

PixelShaderOutput main(VertexShaderOutput input)
{
	PixelShaderOutput output;
	float4 transformedUV = mul(float4(input.texcoord, 0.0f, 1.0f), gMaterial.uvTransform);
	float4 textureColor = gtexture.Sample(gSampler, transformedUV.xy);
	if (gMaterial.enableLighting)
	{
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
		float3 ambient = albedo * gAmbientLight.color.rgb * gAmbientLight.intensity;
		float3 diffuse = albedo * gDirectionalLight.color.rgb * NdotL * gDirectionalLight.intensity;
		float3 specular = gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float3(1.0f, 1.0f, 1.0f);
		float3 pointHalfVector = normalize(pointLightDirection + toEye);
		float pointSpecularPow = 0.0f;

		if (pointNdotL > 0.0f)
		{
			pointSpecularPow = pow(saturate(dot(normal, pointHalfVector)), max(gMaterial.shininess, 1.0f));
		}

		float3 baseLight = gPointLight.color.rgb * gPointLight.intensity * attenuation;
		
		float3 pointDiffuse = albedo * baseLight * pointNdotL;

		float3 pointSpecular = baseLight * pointSpecularPow;
        
		float3 toSpot = gSpotLight.position - input.worldPosition;
		float spotDist = length(toSpot);
		float3 spotL = toSpot / max(spotDist, 0.0001f);
		float3 spotDir = gSpotLight.direction / max(length(gSpotLight.direction), 0.0001f);
		float cosTheta = dot(-spotL, spotDir);
		float cone = saturate((cosTheta - gSpotLight.cosAngle) / max(1.0f - gSpotLight.cosAngle, 0.0001f));
		float range = saturate(1.0f - spotDist / max(gSpotLight.distance, 0.0001f));
		float falloff = saturate((cosTheta - gSpotLight.cosAngle) / max(gSpotLight.cosFallofSet - gSpotLight.cosAngle, 0.0001f));
		float distanceFalloff = range > 0.0f? pow(range, max(gSpotLight.decay, 0.0001f)): 0.0f;
		float3 spotDiffuse = albedo * gSpotLight.color.rgb * gSpotLight.intensity * falloff * distanceFalloff* saturate(dot(normal, spotL));
		output.color.rgb = ambient + diffuse + specular + pointDiffuse + pointSpecular + spotDiffuse;
		output.color.a = gMaterial.color.a * textureColor.a;
		
	}
	else
	{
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
