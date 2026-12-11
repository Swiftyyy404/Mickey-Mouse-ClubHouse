#version 330 core

struct Material {
    sampler2D texture_diffuse1;
};

uniform Material material;
uniform bool hasDiffuseTexture;
uniform bool roomWalls;
uniform bool roomDoorway;
uniform vec3 objectColor;
uniform vec4 baseColor;
uniform vec3 viewPosition;
uniform vec3 doorwayCenter;
uniform float doorwayHalfWidth;
uniform float doorwayHeight;
uniform float doorwayDepth;
uniform float roomHeight;

struct DirectionalLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float constant;
    float linear;
    float quadratic;
    float cutOff;
    float outerCutOff;
};

uniform DirectionalLight directionalLight;
uniform PointLight pointLight;
uniform SpotLight spotLight;

in vec2 textureUV;
in vec3 worldPosition;
in vec3 worldNormal;
out vec4 fragmentColor;

vec3 illuminate(vec3 albedo, vec3 normal, vec3 viewDirection, vec3 lightDirection,
                vec3 ambient, vec3 diffuse, vec3 specular) {
    float diffuseFactor = max(dot(normal, lightDirection), 0.0);
    vec3 halfwayDirection = normalize(lightDirection + viewDirection);
    float specularFactor = pow(max(dot(normal, halfwayDirection), 0.0), 32.0);
    return albedo * (ambient + diffuse * diffuseFactor) + specular * specularFactor;
}

vec3 applyPointLight(vec3 albedo, vec3 normal, vec3 viewDirection) {
    vec3 offset = pointLight.position - worldPosition;
    float distanceToLight = length(offset);
    vec3 lightDirection = offset / max(distanceToLight, 0.0001);
    float attenuation = 1.0 / (pointLight.constant +
        pointLight.linear * distanceToLight +
        pointLight.quadratic * distanceToLight * distanceToLight);
    return illuminate(albedo, normal, viewDirection, lightDirection,
        pointLight.ambient, pointLight.diffuse, pointLight.specular) * attenuation;
}

vec3 applySpotLight(vec3 albedo, vec3 normal, vec3 viewDirection) {
    vec3 offset = spotLight.position - worldPosition;
    float distanceToLight = length(offset);
    vec3 lightDirection = offset / max(distanceToLight, 0.0001);
    float theta = dot(lightDirection, normalize(-spotLight.direction));
    float intensity = clamp((theta - spotLight.outerCutOff) /
        (spotLight.cutOff - spotLight.outerCutOff), 0.0, 1.0);
    float attenuation = 1.0 / (spotLight.constant +
        spotLight.linear * distanceToLight +
        spotLight.quadratic * distanceToLight * distanceToLight);
    return illuminate(albedo, normal, viewDirection, lightDirection,
        spotLight.ambient, spotLight.diffuse, spotLight.specular) * attenuation * intensity;
}

void main() {
    vec3 normal = normalize(worldNormal);
    if (!gl_FrontFacing)
        normal = -normal;

    if (roomWalls && (abs(normal.y) > 0.5 ||
        worldPosition.y < 3.0 || worldPosition.y > roomHeight - 3.0))
        discard;

    if (roomWalls && roomDoorway &&
        abs(worldPosition.z - doorwayCenter.z) < doorwayDepth &&
        abs(worldPosition.x - doorwayCenter.x) < doorwayHalfWidth &&
        worldPosition.y < doorwayHeight)
        discard;

    vec4 albedoSample = hasDiffuseTexture
        ? texture(material.texture_diffuse1, textureUV)
        : baseColor * vec4(objectColor, 1.0);
    vec3 albedo = albedoSample.rgb;

    if (roomWalls) {
        float wallCoordinate = abs(normal.x) > abs(normal.z) ? worldPosition.z : worldPosition.x;
        float panelPosition = mod(wallCoordinate + 10000.0, 96.0);
        float panelSeam = 1.0 - smoothstep(0.8, 2.0, min(panelPosition, 96.0 - panelPosition));
        float lowerWall = 1.0 - smoothstep(82.0, 87.0, worldPosition.y);
        float dadoRail = 1.0 - smoothstep(1.0, 2.5, abs(worldPosition.y - 88.0));
        float crownRail = 1.0 - smoothstep(1.0, 2.5, abs(worldPosition.y - 270.0));
        float grain = fract(sin(dot(floor(worldPosition.xz * 0.13), vec2(12.9898, 78.233))) * 43758.5453);
        vec3 panelColor = mix(albedo * 0.76, albedo * (0.91 + grain * 0.04), panelSeam);
        vec3 upperColor = albedo * (0.96 + grain * 0.04);
        albedo = mix(upperColor, panelColor, lowerWall * 0.92);
        albedo = mix(albedo, albedo * 0.70, max(dadoRail, crownRail) * 0.8);
    }

    vec3 viewDirection = normalize(viewPosition - worldPosition);
    vec3 directionalDirection = normalize(-directionalLight.direction);
    vec3 lighting = illuminate(albedo, normal, viewDirection, directionalDirection,
        directionalLight.ambient, directionalLight.diffuse, directionalLight.specular);
    lighting += applyPointLight(albedo, normal, viewDirection);
    lighting += applySpotLight(albedo, normal, viewDirection);
    fragmentColor = vec4(lighting, albedoSample.a);
}
