#version 460 core

in vec4 worldPos;
in vec3 worldNor;
uniform vec3 cameraPos;

uniform sampler2D textureUnitID;
in vec2 uv;

out vec4 fragColor;

const float constantFactor = 1.0;
// const float linearFactor = 0.9;
// const float quadraticFactor = 0.32;
const float linearFactor = 0.0;
const float quadraticFactor = 0.0;

uniform int shininess = 32;
uniform float specularIntensity = 1.0f;

float attenuation(float d) {
    return 1.0 / (constantFactor + linearFactor * d + quadraticFactor * d * d);
}

void main() {
    vec3 lightPosition = vec3(0.0, 1.0, 1.0);
    // vec3 lightDir = normalize(lightPosition - worldPos.xyz);
    vec3 toLight = lightPosition - worldPos.xyz;
    float dist = length(toLight);
    vec3 lightDir = toLight / dist;

    float diff = max(dot(normalize(lightDir), normalize(worldNor)), 0.0);

    vec4 ambient = vec4(0.05, 0.05, 0.05, 1.0);

    vec3 reflectDir = reflect(-lightDir, normalize(worldNor));

    vec3 viewDir = normalize(cameraPos - worldPos.xyz);

    float spec = 0.0;
    if (diff > 0.0) {
        spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
    }

    float att = attenuation(dist);

    vec4 objectColor = texture(textureUnitID, uv);

    fragColor = ambient * objectColor + att * (diff * objectColor + specularIntensity * spec * vec4(1.0, 1.0, 1.0, 1.0));
}