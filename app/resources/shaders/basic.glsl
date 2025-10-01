//#shader vertex
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec2 TexCoords;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = aNormal;
    TexCoords = aTexCoords;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}

//#shader fragment
#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec3 Normal;

struct Material{
 sampler2D texture_diffuse1;
 sampler2D texture_specular1;
 float shininess;
}

struct DirLight{
vec3 direction;
vec3 ambient;
vec3 diffuse;
vec3 specular;
};

struct SpotLight{
vec3 position;
vec3 direction;
float cutOff;
float outercutOff;

float constant;
float linear;
float quadratic;

vec3 ambient;
vec3 diffuse;
vec3 specular;

};

uniform DirLight dirLight;
uniform SpotLight spotLight;
uniform vec3 viewPos;
uniform Material material;

vec3 CalcDirLight(DirLight light,vec3 normal,vec3 viewDir);

vec3 CalcSpotLight(SpotLight light,vec3 normal,vec3 fragPos,vec3 viewDir);

void main() {
    vec3 norm=normalize(Normal);
    vec3 viewDir=normalize(viewPos-FragPos);
    vec3 result=CalcDirLight(dirLight,norm,viewDir);
    result+=CalcSpotLight(spotLight,norm,FragPos,viewDir);
    FragColor = vec4(result, 1.0);
}

vec3 CalcDirLight(DirLight light,vec3 normal,vec3 viewDir){
vec3 lightDir=normalize(-light.direction);
float diff=max(dot(normal,lightDir),0.0);

vec3 reflectDir=reflect(-lightDir,normal);
float spec=pow(max(dot(viewDir,reflectDir),0.0),material.shininess);

vec3 ambient=light.ambient * vec3(texture(material.texture_diffuse1,TexCoords));
vec3 diffuse=light.diffuse*diff*vec3(texture(material.texture_diffuse1,TexCoords));
vec3 specular=light.specular*spec*vec3(texture(material.texture_specular1,TexCoords));
return (ambient+diffuse+specular);
}


vec3 CalcSpotLight(SpotLight light,vec3 normal,vec3 fragPos,vec3 viewDir){
vec3 lightDir=normalize(light.position-fragPos);
float diff=max(dot(normal,lightDir),0.0);

vec3 reflectDir=reflect(-lightDir,normal);
float spec=pow(max(dot(viewDir,reflectDir),0.0),material.shininess);

float distance=length(light.position-fragPos);
float attenuation=1.0/(light.constant +light.linear *distance+light.quadratic*(distance*distance));

float theta=dot(lightDir,normalize(-light.direction));
float epsilon=light.cutOff-light.outercutOff;
float intensity=clamp((theta-light.outercutOff)/epsilon,0.0,1.0);

vec3 ambient=light.ambient*vec3(texture(material.texture_diffuse1,TexCoords));
vec3 diffuse=light.diffuse*diff*vec3(texture(material.texture_diffuse1,TexCoords));
vec3 specular=light.specular*spec*vec3(texture(material.texture_specular1,TexCoords));
ambient*=attenuation*intensivity;
diffuse*=attenuation*intensivity;
specular*=attenuation*intensivity;
return(ambient+diffuse+specular);


}