#version 460 core

in vec4 worldPos;
in vec3 worldNor;
uniform vec3 cameraPos;

// #define MAX_LIGHTS 16;

// struct light {
//     vec3 position;
//     vec3 color;
// };

// uniform light lights[MAX_LIGHTS];

out vec4 fragColor;

const float constantFactor = 1.0;
const float linearFactor = 0.09;
const float quadraticFactor = 0.032;

float attenuation(float d) {
    return 1.0 / (constantFactor + linearFactor * d + quadraticFactor * d * d);
}

void main() {
    vec3 lightPosition = vec3(0.0, 0.0, 0.0);
    // vec3 lightDir = normalize(lightPosition - worldPos.xyz); // no attenuation
    vec3 toLight = lightPosition - worldPos.xyz;
    float dist = length(toLight);
    vec3 lightDir = toLight / dist;

    float diff = max(dot(normalize(lightDir), normalize(worldNor)), 0.0);

    vec3 reflectDir = reflect(-lightDir, normalize(worldNor));

    vec3 viewDir = normalize(cameraPos - worldPos.xyz);

    float spec = 0.0;
    if (diff > 0.0) {
        spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    }

    float att = attenuation(dist);

    vec4 objectColor = vec4(0.8, 0.0, 0.0, 1.0);
    vec4 ambient = vec4(0.1, 0.1, 0.1, 1.0);

    fragColor = ambient * objectColor + att * (diff * objectColor + spec * vec4(1.0, 1.0, 1.0, 1.0));
}