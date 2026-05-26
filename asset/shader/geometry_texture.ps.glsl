#version 450 core

layout(location = 0) out vec4 tGNormal;
layout(location = 1) out vec4 tGAlbedo;
layout(location = 2) out vec4 tGPhong;

layout(binding = 0) uniform sampler2D tDiffuse;

layout(std430, binding = 3) readonly buffer uMaterial
{
	vec3 diffuse;
	vec3 specular;
	vec3 emissive;
	float shininess;
	float opacity;
} material;

in vec2 outTexCoord;
in vec3 outNormal;

void main()
{
	tGNormal = vec4(outNormal * 0.5 + 0.5, 1.0);
	tGAlbedo = texture(tDiffuse, outTexCoord) * vec4(material.diffuse, material.opacity);
	tGPhong = vec4(material.specular * 255.0 + material.emissive * 255.0 * 255.0, material.shininess * 100.0);
}