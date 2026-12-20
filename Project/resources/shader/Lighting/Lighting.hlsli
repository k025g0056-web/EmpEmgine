#ifndef LIGHTING_HLSLI
#define LIGHTING_HLSLI

#include"Light.hlsli"

ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);
ConstantBuffer<PointLight> gPointLight : register(b3);
ConstantBuffer<SpotLight> gSpotLight : register(b4);
ConstantBuffer<AmbientLight> gAmbientLight : register(b5);

float3 CalcAmbient(float3 albedo){
	return albedo * gAmbientLight.color.rgb * gAmbientLight.intensity;
}


float3 CalcPoint(float3 albedo,float3 normal,float3 worldPosition,float3 toEye,float shininess){
	
	if (gPointLight.radius <= 0.0f){
		return float3(0, 0, 0);
	}

	float3 toLight = gPointLight.position - worldPosition;
	float dist = length(toLight);
	float3 L = toLight / max(dist, 0.0001f);

	float range = saturate(1.0f - dist / gPointLight.radius);
	float attenuation = range > 0.0f? pow(range, max(gPointLight.decay, 0.0001f)): 0.0f;

	float NdotL = saturate(dot(normal, L));
	float3 baseLight = gPointLight.color.rgb* gPointLight.intensity * attenuation;

	float3 diffuse = albedo * baseLight * NdotL;

	float3 halfSum = L + toEye;
	float3 H = halfSum / max(length(halfSum), 0.0001f);

	float specularPow = 0.0f;
	if (NdotL > 0.0f){
		specularPow = pow(saturate(dot(normal, H)),max(shininess, 1.0f));
	}

	float3 specular = baseLight * specularPow;

	return diffuse + specular;
}

float3 CalcDirection(float3 albedo, float3 normal,float3 toEye,float1 shininess){
	float3 toLight = normalize(-gDirectionalLight.direction);
	float NdotL = saturate(dot(normal, toLight));
	float3 halfVector = normalize(toLight + toEye);
	float specularPow = 0.0f;
	if (NdotL > 0.0f){
		specularPow = pow(saturate(dot(normal, halfVector)), max(shininess, 1.0f));
	}
	
	float3 diffuse = albedo * gDirectionalLight.color.rgb * NdotL * gDirectionalLight.intensity;
	float3 specular = gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float3(1.0f, 1.0f, 1.0f);
		
	return diffuse + specular;
}

float3 CalcSpot(float3 albedo,float3 normal,float3 worldPosition){
	float3 toSpot = gSpotLight.position - worldPosition;
	float spotDist = length(toSpot);
	float3 spotL = toSpot / max(spotDist, 0.0001f);
	float3 spotDir = gSpotLight.direction / max(length(gSpotLight.direction), 0.0001f);
	float cosTheta = dot(-spotL, spotDir);
	float cone = saturate((cosTheta - gSpotLight.cosAngle) / max(1.0f - gSpotLight.cosAngle, 0.0001f));
	float range = saturate(1.0f - spotDist / max(gSpotLight.distance, 0.0001f));
	float falloff = saturate((cosTheta - gSpotLight.cosAngle) / max(gSpotLight.cosFallofSet - gSpotLight.cosAngle, 0.0001f));
	float distanceFalloff = range > 0.0f ? pow(range, max(gSpotLight.decay, 0.0001f)) : 0.0f;
	float3 spotDiffuse = albedo * gSpotLight.color.rgb * gSpotLight.intensity * falloff * distanceFalloff * saturate(dot(normal, spotL));
		
	return spotDiffuse;
}

#endif