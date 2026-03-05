#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

// mat4 占 4 个 location：3,4,5,6
layout(location = 3) in mat4 aInstanceModel;

uniform mat4 uView;
uniform mat4 uProj;

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV;

void main()
{
    vec4 worldPos = aInstanceModel * vec4(aPos, 1.0);
    vWorldPos = worldPos.xyz;

    vNormal = mat3(aInstanceModel) * aNormal;
    vUV = aUV;

    gl_Position = uProj * uView * worldPos;
}