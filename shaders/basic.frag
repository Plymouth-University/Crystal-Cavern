#version 430 core

in vec3 normalOut;
out vec4 FragColour;

void main()
{
    vec3 lightDirection = normalize(vec3(0.4, 1.0, 0.3));
    float shade = 0.35 + 0.65 * abs(dot(normalize(normalOut), lightDirection));
    FragColour = vec4(vec3(0.55, 0.5, 0.6) * shade, 1.0);
}