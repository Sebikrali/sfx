#version 460 core

in vec3 fragPos;
in vec3 fragNormal;
in vec2 fragUV;

uniform vec3 viewPos;

struct PointLight {
    vec4 pos;
    vec4 color;
    vec4 attenuation;
};
struct DirLight {
    vec4 direction;
    vec4 color;
};
struct SpotLight {
    vec4 pos;
    vec4 direction;
    vec4 color_and_cutoff; // .w = cutoff angle in radians
};
layout(std140, binding = BINDING_POINT_LIGHTS) uniform Lights {
    PointLight pointLights[NUM_POINT_LIGHTS];
    DirLight dirLights[NUM_DIR_LIGHTS];
    SpotLight spotLights[NUM_SPOT_LIGHTS];
};

uniform SpotLight flashlight;

struct Material {
    vec4 coefficients;
    vec3 color;
};
uniform Material material;

uniform sampler2D Texture;

uniform vec4 lightMode;
uniform vec3 drawNormalsUVs;
uniform vec2 hideMaterialTexture;

out vec4 color;


vec3 calc_pointlight(PointLight light, vec3 n, vec4 matCoeffs);
vec3 calc_dirlight(DirLight light, vec3 n, vec4 matCoeffs);
vec3 calc_spotlight(SpotLight light, vec3 n, vec4 matCoeffs);

void main() {
    if (drawNormalsUVs.x == 1.0) {
        color = vec4(normalize(fragNormal), 1.0);
        return;
    } else if (drawNormalsUVs.y == 1.0) {
        color = vec4(fragUV, 0.0, 1.0);
        return;
    }

    float mixFactor = 0.5;
    vec4 matCoeffs = material.coefficients;
    vec3 matColor = material.color;
    // TODO: these should probably not be branches, horrendous performance, use a uniform int + switch statement
    if (hideMaterialTexture.x == 1.0) {
        // HACK: this should be handled differently, but is dependent on how i use this shader
        matCoeffs = vec4(0.0, 1.0, 0.0, 1.0);
        matColor = vec3(1.0);
        mixFactor = 1.0;
    }

    vec3 texColor = texture(Texture, fragUV).xyz;
    if (hideMaterialTexture.y == 1.0) {
        texColor = vec3(1.0);
        mixFactor = 0.0;
    }

    vec3 fragColor = mix(matColor, texColor, mixFactor);

    if (lightMode.w == 0.0) {
        color = vec4(fragColor, 1.0);
        return;
    }

    vec3 norm = normalize(fragNormal);
    vec3 light = vec3(.0);
    // We have a dummy at i=0 of each lighting array, because arrays of dimension 0 are not allowed
    for (uint i = 1; i < NUM_POINT_LIGHTS; i++) {
        light += calc_pointlight(pointLights[i], norm, matCoeffs);
    }
    for (uint i = 1; i < NUM_DIR_LIGHTS; i++) {
        light += calc_dirlight(dirLights[i], norm, matCoeffs);
    }
    for (uint i = 1; i < NUM_SPOT_LIGHTS; i++) {
        light += calc_spotlight(spotLights[i], norm, matCoeffs);
    }

    fragColor += calc_spotlight(flashlight, norm, matCoeffs);
    color = vec4(fragColor * light, 1.0);
}

vec3 calc_pointlight(PointLight light, vec3 n, vec4 matCoeffs) {
    vec3 lightDir = light.pos.xyz - fragPos;
    float dist = length(lightDir);
    float attenuation = 1.0 / (light.attenuation.x + light.attenuation.y * dist + light.attenuation.z * (dist * dist));
    lightDir = normalize(lightDir);

    vec3 lightColor = light.color.xyz;
    vec3 ambient = lightColor * matCoeffs.x * attenuation;

    vec3 diffuse = lightColor * (matCoeffs.y * max(dot(lightDir, n), 0.0)) * attenuation;

    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, n);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), matCoeffs.w);
    vec3 specular = lightColor * matCoeffs.z * spec * attenuation;

    return (lightMode.x * ambient + lightMode.y * diffuse + lightMode.z * specular) * material.color;
}

vec3 calc_dirlight(DirLight light, vec3 n, vec4 matCoeffs) {
    vec3 lightDir = normalize(light.direction.xyz);
    vec3 lightColor = light.color.xyz;

    vec3 ambient = lightColor * matCoeffs.x;

    vec3 diffuse = lightColor * (matCoeffs.y * max(dot(lightDir, n), 0.0));

    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, n);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), matCoeffs.w);
    vec3 specular = lightColor * matCoeffs.z * spec;

    return (lightMode.x * ambient + lightMode.y * diffuse + lightMode.z * specular) * material.color;
}

vec3 calc_spotlight(SpotLight light, vec3 n, vec4 matCoeffs) {
    vec3 lightColor = light.color_and_cutoff.xyz;

    vec3 ambient = lightColor * matCoeffs.x;

    vec3 lightDir = normalize(light.pos.xyz - fragPos);
    vec3 spotDir = normalize(-light.direction.xyz);

    float theta = dot(lightDir, spotDir);
    if (theta < light.color_and_cutoff.w) {
        return lightMode.x * ambient * material.color;
    }

    vec3 diffuse = lightColor * (matCoeffs.y * max(dot(lightDir, n), 0.0));

    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, n);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), matCoeffs.w);
    vec3 specular = lightColor * matCoeffs.z * spec;

    return (lightMode.x * ambient + lightMode.y * diffuse + lightMode.z * specular) * material.color;
}

