#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
uniform float threshold;
out vec4 color;

void
main()
{
    vec3 hdrColor = texture(screenTexture, uv).rgb;
    float luminance = dot(hdrColor, vec3(0.2126, 0.7152, 0.0722));
    color = vec4(luminance > threshold ? hdrColor : vec3(0.0), 1.0);
}
