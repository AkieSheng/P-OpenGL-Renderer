#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform vec3 uCameraPos;

uniform vec3 uLightPos;
uniform vec3 uLightColor;

uniform sampler2D uDiffuseTex;
uniform int uUseTexture; // 0/1

void main()
{
    vec3 N = normalize(vNormal);
    vec3 L = normalize(uLightPos - vWorldPos);
    vec3 V = normalize(uCameraPos - vWorldPos);
    vec3 R = reflect(-L, N);

    vec3 albedo = (uUseTexture == 1) ? texture(uDiffuseTex, vUV).rgb : vec3(0.80);

    vec3 ambient = 0.18 * albedo;

    float diff = max(dot(N, L), 0.0);
    diff = max(diff, 0.10); // 背面环境散射
    vec3 diffuse = diff * albedo * uLightColor;

    float specPow = 32.0;
    float spec = pow(max(dot(V, R), 0.0), specPow);
    vec3 specular = spec * uLightColor * 0.5;

    vec3 color = ambient + diffuse + specular;
    FragColor = vec4(color, 1.0);
}