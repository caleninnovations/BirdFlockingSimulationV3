#version 330 core

in vec3 vNormal;
in vec3 vFragPos;
in vec3 vBaseColor;

out vec4 FragColor;

uniform vec3 uLightDir;   // Directional light (normalized, points *from the light*)
uniform vec3 uViewPos;

void main() {
    vec3 normal = normalize(vNormal);

    // === Ambient lighting (global) ===
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * vBaseColor;

    // === Diffuse lighting (directional) ===
    vec3 lightDir = normalize(-uLightDir); // Light coming *toward* the surface
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * vBaseColor;

    // === Specular lighting (Blinn-Phong) ===
    vec3 viewDir = normalize(uViewPos - vFragPos);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 32.0);
    float specularStrength = 0.5;
    vec3 specular = specularStrength * spec * vec3(1.0);

    // === Final color ===
    vec3 color = ambient + diffuse + specular;
    FragColor = vec4(color, 1.0);
}