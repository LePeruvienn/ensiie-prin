#version 330 core

in vec4 vColor;
in vec3 vWorldPosition;
in vec3 vNormal;

out vec4 fFragColor;

uniform vec3 uCameraPosition;

uniform float uAmbientStrength;
uniform vec3 uLightPos;
uniform vec3 uLightColor;

uniform samplerCube uTextureCube;

float specularStrength = 0.2;
float shininess = 16.0;

float diffuseStrength = 0.6;
float rimStrength = 0.2;
float rimExponent = 4.0;
float skyMipLevel = 10.0;

float gamma = 2.2;

void main()
{
    vec3 norm     = normalize(vNormal);
    vec3 lightDir = normalize(uLightPos - vWorldPosition);
    vec3 viewDir  = normalize(uCameraPosition - vWorldPosition);

    // ambient par rapport à la skybox
    vec3 skyColor = textureLod(uTextureCube, vec3(0.0, 1.0, 0.0), skyMipLevel).rgb;
    vec3 ambient  = uAmbientStrength * skyColor;

    // diffuse
    float diff    = max(dot(norm, lightDir), 0.0);
    vec3  diffuse = diff * uLightColor * diffuseStrength;

    // specular 
    vec3  halfDir  = normalize(lightDir + viewDir);
    float spec     = pow(max(dot(norm, halfDir), 0.0), shininess);
    vec3  specular = specularStrength * spec * uLightColor;

	// rim light
    float rim     = pow(1.0 - max(dot(viewDir, norm), 0.0), rimExponent);
    vec3 rimColor = rim * skyColor * rimStrength;

    vec3 result = (ambient + diffuse + specular) * vColor.rgb +  rimColor;

    // application du gamma
    result = result / (result + vec3(1.0));
    result = pow(result, vec3(1.0 / gamma));

    fFragColor = vec4(result, vColor.a);
}
