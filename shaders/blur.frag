#version 330 core

in vec2 uv;
uniform sampler2D screenTexture;
out vec4 color;

void
main()
{
    vec2 texelSize = 1.0/vec2(textureSize(screenTexture, 0));
    float weights[9] = float[](
        1.0, 2.0, 1.0,
        2.0, 4.0, 2.0,
        1.0, 2.0, 1.0
    );
    vec3 sum = vec3(0.0);

    for (int y = -1; y <= 1; ++y)
        for (int x = -1; x <= 1; ++x)
        {
            int index = (y + 1)*3 + x + 1;
            sum += texture(screenTexture, uv + vec2(x, y)*texelSize).rgb*weights[index];
        }

    color = vec4(sum/16.0, 1.0);
}
