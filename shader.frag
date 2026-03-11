#version 330 core
in vec3 Normal;
out vec4 FragColor;

void main() {
    vec3 lightDir = normalize(vec3(1.0,1.0,1.0));
    float brightness = max(dot(normalize(Normal), lightDir), 0.0);
    vec3 baseColor = vec3(0.8,0.3,0.02);
    vec3 color = brightness * baseColor;
    FragColor = vec4(color,1.0);
}