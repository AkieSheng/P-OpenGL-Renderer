#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;
in vec4 vLightSpacePos;

out vec4 FragColor;

uniform vec3 uCameraPos;

uniform vec3 uLightPos;
uniform vec3 uLightColor;

uniform sampler2D uDiffuseTex;
uniform int uUseTexture;

uniform sampler2D uShadowMap;  // depth texture
uniform float uShadowBias;     // 0.002 ~ 0.01
uniform int uUsePCF;           // 0/1

float ShadowFactor(vec4 lightSpacePos)
{
    vec3 projCoords = lightSpacePos.xyz / lightSpacePos.w;
    projCoords = projCoords * 0.5 + 0.5;

    // 在远平面以外或超出范围认为不在阴影中
    if (projCoords.z > 1.0) return 0.0;
    if (projCoords.x < 0.0 || projCoords.x > 1.0 || projCoords.y < 0.0 || projCoords.y > 1.0) return 0.0;

    float currentDepth = projCoords.z;

    vec2 texelSize = 1.0 / vec2(textureSize(uShadowMap, 0));

    if (uUsePCF == 0)
    {
        float closestDepth = texture(uShadowMap, projCoords.xy).r;
        return (currentDepth - uShadowBias > closestDepth) ? 1.0 : 0.0;
    }

    // 3x3 PCF
    float shadow = 0.0;
    for (int x = -1; x <= 1; ++x)
    for (int y = -1; y <= 1; ++y)
    {
        float pcfDepth = texture(uShadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
        shadow += (currentDepth - uShadowBias > pcfDepth) ? 1.0 : 0.0;
    }
    shadow /= 9.0;
    return shadow;
}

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

    float shadow = ShadowFactor(vLightSpacePos); // 0..1
    vec3 color = ambient + (1.0 - shadow) * (diffuse + specular);

    FragColor = vec4(color, 1.0);
}